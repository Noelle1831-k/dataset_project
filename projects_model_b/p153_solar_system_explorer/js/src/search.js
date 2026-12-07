"use strict";

const { CliError, parseInteger, rejectUnknown } = require("./lexer");
const { KINDS, metricValue } = require("./domain");
const { computeStats, entityLine, statsLine } = require("./metrics");

function compareEntities(left, right, sortKey, descending) {
  let a;
  let b;
  if (sortKey === "name") {
    a = left.name;
    b = right.name;
  } else if (sortKey === "radius") {
    a = left.radiusKm;
    b = right.radiusKm;
  } else if (sortKey === "period") {
    a = left.periodDays;
    b = right.periodDays;
  } else {
    a = left.orbitKm;
    b = right.orbitKm;
  }
  if (a !== b) {
    if (descending) {
      return a > b ? -1 : 1;
    }
    return a < b ? -1 : 1;
  }
  return left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0);
}

function selectEntities(registry, args, allowed) {
  rejectUnknown(args, allowed);
  const kind = args.kind;
  const parent = args.parent;
  if (kind !== undefined && !KINDS.includes(kind)) {
    throw new CliError("ERR ARG");
  }
  return registry.entities().filter((entity) => {
    if (kind !== undefined && entity.kind !== kind) {
      return false;
    }
    if (parent !== undefined && entity.parent !== parent) {
      return false;
    }
    return true;
  });
}

function filterCommand(registry, args) {
  const selected = selectEntities(registry, args, ["kind", "parent", "sort", "order", "limit"]);
  const sortKey = args.sort === undefined ? "orbit" : args.sort;
  const order = args.order === undefined ? "asc" : args.order;
  if (!["orbit", "radius", "period", "name"].includes(sortKey) || !["asc", "desc"].includes(order)) {
    throw new CliError("ERR ARG");
  }
  const limit = args.limit === undefined
    ? selected.length
    : parseInteger(args.limit, 1, 1000);
  selected.sort((a, b) => compareEntities(a, b, sortKey, order === "desc"));
  const shown = selected.slice(0, limit);
  const lines = ["COUNT " + shown.length];
  for (const entity of shown) {
    lines.push(entityLine(entity));
  }
  return lines;
}

function leaderboardCommand(registry, args) {
  const selected = selectEntities(registry, args, ["metric", "top", "kind", "parent"]);
  const metric = args.metric;
  if (!["radius", "orbit", "period"].includes(metric)) {
    throw new CliError("ERR ARG");
  }
  const top = args.top === undefined ? 5 : parseInteger(args.top, 1, 100);
  selected.sort((a, b) => compareEntities(a, b, metric, true));
  const values = selected.map((entity) => metricValue(entity, metric));
  const shown = selected.slice(0, top);
  const lines = ["COUNT " + shown.length];
  shown.forEach((entity, index) => {
    lines.push(
      "RANK " + (index + 1) + " id=" + entity.ident + " name=" + entity.name
      + " " + metric + "=" + metricValue(entity, metric)
    );
  });
  lines.push(statsLine(metric, computeStats(values)));
  return lines;
}

module.exports = { compareEntities, filterCommand, leaderboardCommand };
