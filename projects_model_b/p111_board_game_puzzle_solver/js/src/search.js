"use strict";

const {
  InputError, intArg, parseKind, parseStatus,
} = require("./lexer");
const { fieldValue, potentialPoints } = require("./domain");

const FIELDS = ["id", "x", "y", "value", "cost", "points", "status"];

function parseQuery(args) {
  const allowed = ["kind", "status", "min_value", "sort", "order", "limit"];
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new InputError("SYNTAX");
    }
  }
  let kind = "ANY";
  if (args.kind !== undefined) {
    kind = args.kind.toUpperCase();
    if (kind !== "ANY") {
      kind = parseKind(args.kind);
    }
  }
  const status = args.status === undefined
    ? "ANY" : parseStatus(args.status);
  const minValue = args.min_value === undefined
    ? 0 : intArg(args, "min_value", 0, 999);
  const field = (args.sort === undefined ? "id" : args.sort).toLowerCase();
  if (!FIELDS.includes(field)) {
    throw new InputError("BOUNDS");
  }
  const order = (args.order === undefined ? "asc" : args.order).toLowerCase();
  if (order !== "asc" && order !== "desc") {
    throw new InputError("BOUNDS");
  }
  const limit = args.limit === undefined ? -1 : intArg(args, "limit", 0, 1000);
  return { kind, status, minValue, field, descending: order === "desc", limit };
}

function comparePieces(left, right, field, descending) {
  const a = fieldValue(left, field);
  const b = fieldValue(right, field);
  if (a !== b) {
    if (descending) {
      return a > b ? -1 : 1;
    }
    return a < b ? -1 : 1;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function runQuery(registry, args) {
  const options = parseQuery(args);
  const selected = registry.pieces().filter((piece) => {
    if (options.kind !== "ANY" && piece.kind !== options.kind) {
      return false;
    }
    if (options.status !== "ANY" && piece.status !== options.status) {
      return false;
    }
    return piece.value >= options.minValue;
  });
  selected.sort((left, right) => comparePieces(
    left, right, options.field, options.descending));
  const capped = options.limit >= 0
    ? selected.slice(0, options.limit) : selected;
  const lines = [`RESULT count=${capped.length}`];
  for (const piece of capped) {
    lines.push(`PIECE id=${piece.id} x=${piece.x} y=${piece.y} ` +
      `value=${piece.value} cost=${piece.cost} kind=${piece.kind} ` +
      `status=${piece.status} points=${potentialPoints(piece)}`);
  }
  return lines;
}

module.exports = { parseQuery, runQuery, FIELDS };
