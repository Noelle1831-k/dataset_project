"use strict";

const lexer = require("./lexer");
const metrics = require("./metrics");

const FIELD_SET = new Set([
  "id", "bpm", "duration", "style", "color", "zoom", "score",
  "peak", "energy", "complexity", "band", "low", "mid", "high",
]);
const TEXT_FIELDS = new Set(["id", "style", "color", "band"]);

function parseQuery(args) {
  if (args.length === 0) throw new lexer.DecodeError("ARG");
  const predicate = lexer.parsePredicate(args[0]);
  if (!FIELD_SET.has(predicate.field)) throw new lexer.DecodeError("ARG");
  const pairs = lexer.parseAssignments(args.slice(1));
  const modifiers = {};
  for (const pair of pairs) {
    if (!["limit", "sort", "order"].includes(pair.key)) {
      throw new lexer.DecodeError("ARG");
    }
    modifiers[pair.key] = pair.value;
  }
  const limit = lexer.parseInteger(modifiers.limit || "0", 0, 100);
  const sortField = modifiers.sort || "id";
  if (!FIELD_SET.has(sortField)) throw new lexer.DecodeError("ARG");
  const order = modifiers.order || "asc";
  if (order !== "asc" && order !== "desc") throw new lexer.DecodeError("ARG");
  let value = predicate.value;
  if (TEXT_FIELDS.has(predicate.field)) {
    if (predicate.operator !== "==" && predicate.operator !== "!=") {
      throw new lexer.DecodeError("ARG");
    }
  } else {
    value = lexer.parseInteger(value, -1000000000, 1000000000);
  }
  return {
    field: predicate.field, operator: predicate.operator, value,
    limit, sort: sortField, order,
  };
}

function matches(row, field, operator, operand) {
  const left = row[field];
  switch (operator) {
    case "==": return left === operand;
    case "!=": return left !== operand;
    case "<": return left < operand;
    case "<=": return left <= operand;
    case ">": return left > operand;
    default: return left >= operand;
  }
}

function compareRows(left, right, field) {
  if (left[field] < right[field]) return -1;
  if (left[field] > right[field]) return 1;
  return 0;
}

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function select(repository, query) {
  const rows = repository.allTracks().map((track) => metrics.view(track));
  const chosen = rows.filter((row) =>
    matches(row, query.field, query.operator, query.value));
  chosen.sort((left, right) => {
    const primary = compareRows(left, right, query.sort);
    if (primary !== 0) return query.order === "desc" ? -primary : primary;
    return compareIds(left, right);
  });
  return query.limit > 0 ? chosen.slice(0, query.limit) : chosen;
}

module.exports = { parseQuery, matches, select };
