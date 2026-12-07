"use strict";

const { parseInteger, validQueryField, validOp, compare } = require("./parser");

function matches(plane, field, op, value) {
  return compare(plane.fieldValue(field), op, value);
}

function filterIds(sq, field, op, value) {
  const result = [];
  for (const pid of sq.sortedIds()) {
    const plane = sq.find(pid);
    if (plane === null) {
      continue;
    }
    if (matches(plane, field, op, value)) {
      result.push(pid);
    }
  }
  return result;
}

function cmdQuery(sq, args) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const field = validQueryField(args[1]);
  const op = validOp(args[2]);
  const value = parseInteger(args[3], -100000, 100000);
  if (field === null || op === null || value === null) {
    return "ERR ARG";
  }
  const matched = filterIds(sq, field, op, value);
  const lines = ["OK QUERY " + matched.length];
  for (const pid of matched) {
    lines.push(pid);
  }
  return lines.join("\n");
}

module.exports = { cmdQuery, filterIds, matches };
