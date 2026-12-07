"use strict";
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const metrics = require("./metrics");

// Stateful operations layered over a registry and journal.
function createEngine(repository, journal) {
  function add(args) {
    if (args.length !== 6) return ["ERR BAD_ARG"];
    const [rid, from, to, ds, tr, q] = args;
    if (![rid, from, to].every(lexer.validName)) return ["ERR BAD_ID"];
    const distance = lexer.parseInteger(ds, 1, 100000);
    const traffic = lexer.parseInteger(tr, 0, 100);
    const quality = lexer.parseInteger(q, 0, 100);
    if (distance === null || traffic === null || quality === null) return ["ERR BAD_ARG"];
    if (repository.find(rid) !== undefined) return ["ERR DUP_ID"];
    const road = domain.createRoad(rid, from, to, distance, traffic, quality);
    repository.insert(road);
    journal.recordAdd(road);
    return [`OK ADDED ${rid}`];
  }

  function update(args) {
    if (args.length < 2) return ["ERR BAD_ARG"];
    const rid = args[0];
    if (!lexer.validName(rid)) return ["ERR BAD_ID"];
    const current = repository.find(rid);
    if (current === undefined) return ["ERR NOT_FOUND"];
    const decoded = lexer.decodeFields(args.slice(1), domain.ROAD_FIELDS);
    if (decoded.error !== null) return [`ERR ${decoded.error}`];
    if (Object.keys(decoded.fields).length === 0) return ["ERR BAD_ARG"];
    const values = {};
    for (const field of domain.ROAD_FIELDS) {
      if (!Object.prototype.hasOwnProperty.call(decoded.fields, field)) {
        values[field] = current[field];
        continue;
      }
      const [low, high] = domain.BOUNDS[field];
      const value = lexer.parseInteger(decoded.fields[field], low, high);
      if (value === null) return ["ERR BAD_ARG"];
      values[field] = value;
    }
    const old = domain.cloneRoad(current);
    const replaced = domain.createRoad(rid, current.from, current.to,
      values.distance, values.traffic, values.quality);
    repository.replace(replaced);
    journal.recordUpdate(old);
    return [`OK UPDATED ${rid} distance=${replaced.distance} `
      + `traffic=${replaced.traffic} quality=${replaced.quality}`];
  }

  function remove(args) {
    if (args.length !== 1) return ["ERR BAD_ARG"];
    const rid = args[0];
    if (!lexer.validName(rid)) return ["ERR BAD_ID"];
    const road = repository.find(rid);
    if (road === undefined) return ["ERR NOT_FOUND"];
    repository.remove(rid);
    journal.recordRemove(road);
    return [`OK REMOVED ${rid}`];
  }

  function inspect(args) {
    if (args.length !== 1) return ["ERR BAD_ARG"];
    const rid = args[0];
    if (!lexer.validName(rid)) return ["ERR BAD_ID"];
    const road = repository.find(rid);
    if (road === undefined) return ["ERR NOT_FOUND"];
    return [`OK INSPECT ${rid} from=${road.from} to=${road.to} `
      + `distance=${road.distance} traffic=${road.traffic} quality=${road.quality}`];
  }

  function route(args) {
    if (args.length !== 3) return ["ERR BAD_ARG"];
    const [from, to, mode] = args;
    if (!(lexer.validName(from) && lexer.validName(to))) return ["ERR BAD_ID"];
    if (!domain.MODES.includes(mode)) return ["ERR BAD_MODE"];
    const result = search.findRoute(repository, from, to, mode);
    if (result === null) return ["ERR NO_ROUTE"];
    return [`OK ROUTE ${from} ${to} ${mode} cost=${result.cost} `
      + `distance=${result.distance} hops=${result.hops} `
      + `path=${result.nodes.join(">")}`];
  }

  function filter(args) {
    const decoded = lexer.decodeFields(args,
      ["from", "to", "min_quality", "max_traffic", "limit"]);
    if (decoded.error !== null) return [`ERR ${decoded.error}`];
    const criteria = { fromNode: null, toNode: null, minQuality: 0,
      maxTraffic: 100, limit: 5 };
    for (const [key, property] of [["from", "fromNode"], ["to", "toNode"]]) {
      if (Object.prototype.hasOwnProperty.call(decoded.fields, key)) {
        if (!lexer.validName(decoded.fields[key])) return ["ERR BAD_ID"];
        criteria[property] = decoded.fields[key];
      }
    }
    for (const [key, low, high, property] of [
      ["min_quality", 0, 100, "minQuality"],
      ["max_traffic", 0, 100, "maxTraffic"],
      ["limit", 1, 50, "limit"],
    ]) {
      if (Object.prototype.hasOwnProperty.call(decoded.fields, key)) {
        const value = lexer.parseInteger(decoded.fields[key], low, high);
        if (value === null) return ["ERR BAD_ARG"];
        criteria[property] = value;
      }
    }
    const rows = search.filterRoads(repository, criteria);
    return [`OK FILTER count=${rows.length}`]
      .concat(rows.map((road) => "ROAD " + domain.renderRoad(road)));
  }

  function leaderboard(args) {
    if (args.length !== 2) return ["ERR BAD_ARG"];
    const [mode, limitText] = args;
    if (!domain.RANK_MODES.includes(mode)) return ["ERR BAD_MODE"];
    const limit = lexer.parseInteger(limitText, 1, 50);
    if (limit === null) return ["ERR BAD_ARG"];
    const ranked = search.leaderboard(repository, mode, limit);
    const lines = [`OK LEADERBOARD ${mode} count=${ranked.length}`];
    ranked.forEach((item, index) => {
      lines.push(`RANK ${index + 1} ${item.road.id} score=${item.score} `
        + `quality=${item.road.quality} traffic=${item.road.traffic}`);
    });
    return lines;
  }

  function rollback(args) {
    if (args.length !== 1) return ["ERR BAD_ARG"];
    const count = lexer.parseInteger(args[0], 1, 1000);
    if (count === null) return ["ERR BAD_ARG"];
    const undone = journal.rewind(count);
    if (undone.error !== null) return [`ERR ${undone.error}`];
    for (const entry of undone.entries) {
      if (entry.kind === "add") repository.remove(entry.road.id);
      else if (entry.kind === "remove") repository.insert(entry.road);
      else repository.replace(entry.road);
    }
    return [`OK ROLLBACK ${count} roads=${repository.size()}`];
  }

  function report(args) {
    if (args.length !== 0) return ["ERR BAD_ARG"];
    return [metrics.renderReport(metrics.evaluateMetrics(repository))];
  }

  return { add, update, remove, inspect, route, filter, leaderboard, rollback, report };
}

module.exports = { createEngine };
