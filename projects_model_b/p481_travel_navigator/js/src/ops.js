"use strict";

const domain = require("./domain.js");
const metrics = require("./metrics.js");
const search = require("./search.js");
const { createJournal } = require("./journal.js");
const { parseUint, validName } = require("./lexer.js");

function shape(pairs, required, optional = []) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return "ERR ARG";
    }
    if (!pairs[key]) {
      return "ERR ARG";
    }
  }
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) {
      return "ERR FIELD";
    }
  }
  return null;
}

function createOperations(registry) {
  const journal = createJournal();

  function add(pairs) {
    const err = shape(
      pairs,
      ["id", "from", "to", "mode", "minutes", "km", "cost", "safety"]
    );
    if (err) {
      return [err];
    }
    if (!validName(pairs.id) || !validName(pairs.from) || !validName(pairs.to)) {
      return ["ERR ARG"];
    }
    const mode = pairs.mode.toUpperCase();
    const built = domain.buildRoute(
      pairs.id, pairs.from, pairs.to, mode,
      parseUint(pairs.minutes), parseUint(pairs.km),
      parseUint(pairs.cost), parseUint(pairs.safety)
    );
    if (built.error) {
      return [built.error];
    }
    const insertError = registry.add(built.route);
    if (insertError) {
      return [insertError];
    }
    journal.recordAdd(built.route);
    return [metrics.renderRoute("OK ADD", built.route)];
  }

  function update(pairs) {
    const err = shape(pairs, ["id"], domain.ROUTE_FIELDS.concat(["mode"]));
    if (err) {
      return [err];
    }
    if (Object.keys(pairs).length < 2) {
      return ["ERR ARG"];
    }
    let route = registry.get(pairs.id);
    if (!route) {
      return ["ERR NOT_FOUND"];
    }
    for (const field of Object.keys(pairs)) {
      if (field === "id") {
        continue;
      }
      let replacement;
      if (field === "mode") {
        replacement = domain.replaceRoute(route, field, pairs[field].toUpperCase());
      } else {
        replacement = domain.replaceRoute(route, field, parseUint(pairs[field]));
      }
      if (replacement.error) {
        return [replacement.error];
      }
      route = replacement.route;
    }
    registry.replaceExisting(route);
    journal.recordUpdate(route);
    return [metrics.renderRoute("OK UPDATE", route)];
  }

  function remove(pairs) {
    const err = shape(pairs, ["id"]);
    if (err) {
      return [err];
    }
    const removeError = registry.remove(pairs.id);
    if (removeError) {
      return [removeError];
    }
    journal.recordRemove(pairs.id);
    return [`OK REMOVE id=${pairs.id}`];
  }

  function plan(pairs) {
    const err = shape(pairs, ["from", "to"], ["mode"]);
    if (err) {
      return [err];
    }
    const src = pairs.from;
    const dst = pairs.to;
    if (!validName(src) || !validName(dst) || src === dst) {
      return ["ERR ARG"];
    }
    const mode = pairs.mode === undefined ? null : pairs.mode.toUpperCase();
    if (mode !== null && !domain.MODE_SET.has(mode)) {
      return ["ERR MODE"];
    }
    const result = search.planPath(registry.routeMap(), src, dst, mode);
    if (result.error) {
      return [result.error];
    }
    return metrics.renderPlan(src, dst, result.legs);
  }

  function filter(pairs) {
    const err = shape(pairs, [], ["mode", "max_minutes", "min_safety", "sort", "limit"]);
    if (err) {
      return [err];
    }
    const result = search.filterRoutes(registry.routeMap(), pairs);
    if (result.error) {
      return [result.error];
    }
    const lines = [`OK FILTER matched=${result.matched} shown=${result.shown.length}`];
    for (const route of result.shown) {
      lines.push(metrics.renderRoute("ROUTE", route));
    }
    lines.push(metrics.renderStats(result.shown));
    return lines;
  }

  function rollback(pairs) {
    const err = shape(pairs, ["version"]);
    if (err) {
      return [err];
    }
    const target = parseUint(pairs.version, 0, 1000000);
    if (target === null) {
      return ["ERR BOUNDS"];
    }
    const restoreError = journal.restore(registry, target);
    if (restoreError) {
      return [restoreError];
    }
    return [`OK ROLLBACK version=${target} count=${registry.count()}`];
  }

  return { add, update, remove, plan, filter, rollback, journal };
}

module.exports = { createOperations, shape };
