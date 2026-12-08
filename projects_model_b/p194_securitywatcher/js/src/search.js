"use strict";

const { KINDS, STATUSES } = require("./domain");
const { parseInteger, parseChoice } = require("./lexer");

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function parseFilters(fields) {
  const spec = {
    status: null,
    kind: null,
    minRisk: 0,
    maxRisk: 100,
    sort: "risk",
    order: "desc",
    limit: null,
  };
  if (hasField(fields, "status")) {
    const result = parseChoice(fields.status, STATUSES);
    if (result.code !== null) {
      return { spec: null, code: "BAD_STATUS" };
    }
    spec.status = result.value;
  }
  if (hasField(fields, "kind")) {
    const result = parseChoice(fields.kind, KINDS);
    if (result.code !== null) {
      return { spec: null, code: "BAD_KIND" };
    }
    spec.kind = result.value;
  }
  for (const [key, property] of [["min_risk", "minRisk"], ["max_risk", "maxRisk"]]) {
    if (hasField(fields, key)) {
      const result = parseInteger(fields[key], 0, 100);
      if (result.code !== null) {
        return { spec: null, code: result.code };
      }
      spec[property] = result.value;
    }
  }
  if (spec.minRisk > spec.maxRisk) {
    return { spec: null, code: "BAD_RANGE" };
  }
  if (hasField(fields, "sort")) {
    const result = parseChoice(fields.sort, ["risk", "id", "name"]);
    if (result.code !== null) {
      return { spec: null, code: "BAD_SORT" };
    }
    spec.sort = result.value;
    spec.order = result.value === "risk" ? "desc" : "asc";
  }
  if (hasField(fields, "order")) {
    const result = parseChoice(fields.order, ["asc", "desc"]);
    if (result.code !== null) {
      return { spec: null, code: "BAD_ORDER" };
    }
    spec.order = result.value;
  }
  if (hasField(fields, "limit")) {
    const result = parseInteger(fields.limit, 0, 1000);
    if (result.code !== null) {
      return { spec: null, code: result.code };
    }
    spec.limit = result.value;
  }
  return { spec, code: null };
}

function selectEntities(entities, spec) {
  let chosen = entities.filter((entity) => {
    if (spec.status !== null && entity.status !== spec.status) {
      return false;
    }
    if (spec.kind !== null && entity.kind !== spec.kind) {
      return false;
    }
    return entity.risk >= spec.minRisk && entity.risk <= spec.maxRisk;
  });
  const descending = spec.order === "desc";
  const byIdent = (a, b) => (a.ident < b.ident ? -1 : a.ident > b.ident ? 1 : 0);
  if (spec.sort === "risk") {
    chosen.sort((a, b) => {
      if (a.risk !== b.risk) {
        return descending ? b.risk - a.risk : a.risk - b.risk;
      }
      return byIdent(a, b);
    });
  } else if (spec.sort === "name") {
    chosen.sort(byIdent);
    chosen.sort((a, b) => {
      const order = a.name < b.name ? -1 : a.name > b.name ? 1 : 0;
      return descending ? -order : order;
    });
  } else {
    chosen.sort((a, b) => (descending ? byIdent(b, a) : byIdent(a, b)));
  }
  if (spec.limit !== null) {
    chosen = chosen.slice(0, spec.limit);
  }
  return chosen;
}

function renderRows(entities) {
  const lines = entities.map((entity) =>
    `ROW id=${entity.ident} name=${entity.name} kind=${entity.kind} risk=${entity.risk} status=${entity.status}`);
  lines.push(`TOTAL n=${entities.length}`);
  return lines;
}

module.exports = { parseFilters, selectEntities, renderRows };
