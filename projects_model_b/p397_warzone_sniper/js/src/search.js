"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

const SORT_FIELDS = ["ID", "DISTANCE", "THREAT", "PRIORITY", "SCORE"];

function primaryValue(target, sortName) {
  if (sortName === "DISTANCE") {
    return target.distance;
  }
  if (sortName === "THREAT") {
    return target.threat;
  }
  if (sortName === "PRIORITY") {
    return target.priority;
  }
  if (sortName === "SCORE") {
    return target.best;
  }
  return target.ident;
}

function compareTargets(left, right, sortName, descending) {
  const first = primaryValue(left, sortName);
  const second = primaryValue(right, sortName);
  if (first !== second) {
    const base = first < second ? -1 : 1;
    return descending ? -base : base;
  }
  if (left.ident === right.ident) {
    return 0;
  }
  return left.ident < right.ident ? -1 : 1;
}

function execute(repository, line) {
  lexer.ensureKeys(line, ["status", "min_threat", "max_distance", "sort", "order", "limit"]);
  const statusText = lexer.optionalText(line, "status", "ANY", 15).toUpperCase();
  if (!["ANY", "ACTIVE", "ELIMINATED"].includes(statusText)) {
    throw new Error("BAD_VALUE");
  }
  const minThreat = lexer.optionalInt(line, "min_threat", 0, 100, 0);
  const maxDistance = lexer.optionalInt(line, "max_distance", 0, 9999, 9999);
  const sortName = lexer.optionalText(line, "sort", "ID", 10).toUpperCase();
  const order = lexer.optionalText(line, "order", "ASC", 10).toUpperCase();
  const limit = lexer.optionalInt(line, "limit", 1, 128, 128);
  if (!SORT_FIELDS.includes(sortName) || !["ASC", "DESC"].includes(order)) {
    throw new Error("BAD_VALUE");
  }
  const selected = [];
  for (const target of repository.getItems().values()) {
    if (statusText === "ACTIVE" && target.status !== domain.ACTIVE) {
      continue;
    }
    if (statusText === "ELIMINATED" && target.status !== domain.ELIMINATED) {
      continue;
    }
    if (target.threat < minThreat || target.distance > maxDistance) {
      continue;
    }
    selected.push(target);
  }
  selected.sort((left, right) => compareTargets(left, right, sortName, order === "DESC"));
  const matched = selected.length;
  const shown = selected.slice(0, limit);
  const lines = shown.map((target) => metrics.renderTargetRow("ROW", target));
  lines.push(`FILTER matched=${matched} shown=${shown.length}`);
  return lines;
}

module.exports = { execute, SORT_FIELDS };
