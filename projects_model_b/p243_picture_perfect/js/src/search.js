"use strict";
// Predicate scanning, multi-key total ordering and bounded top-K selection.

const { readChoice, readInt, strayKey } = require("./lexer");

const FILTER_KEYS = ["row", "col", "state", "minfit", "sort", "order", "limit"];
const STATES = ["placed", "idle", "any"];
const SORT_FIELDS = ["fit", "id", "slot", "rot"];
const ORDERS = ["asc", "desc"];
const DESCENDING_DEFAULT = ["fit", "rot"];

function parseSpec(cmd) {
  if (strayKey(cmd, FILTER_KEYS)) {
    return { spec: null, code: "BAD_ARG" };
  }
  const spec = { row: null, col: null, state: "any", minfit: null, sort: "fit", order: null, limit: 0 };
  for (const key of ["row", "col"]) {
    if (Object.prototype.hasOwnProperty.call(cmd.args, key)) {
      const result = readInt(cmd, key, 0, 49);
      if (result.code) {
        return { spec: null, code: result.code };
      }
      spec[key] = result.value;
    }
  }
  const state = readChoice(cmd, "state", STATES, "any");
  if (state.code) {
    return { spec: null, code: state.code };
  }
  spec.state = state.value;
  if (Object.prototype.hasOwnProperty.call(cmd.args, "minfit")) {
    const minfit = readInt(cmd, "minfit", 0, 100);
    if (minfit.code) {
      return { spec: null, code: minfit.code };
    }
    spec.minfit = minfit.value;
  }
  const sort = readChoice(cmd, "sort", SORT_FIELDS, "fit");
  if (sort.code) {
    return { spec: null, code: sort.code };
  }
  spec.sort = sort.value;
  const order = readChoice(cmd, "order", ORDERS, null);
  if (order.code) {
    return { spec: null, code: order.code };
  }
  spec.order = order.value || (DESCENDING_DEFAULT.includes(spec.sort) ? "desc" : "asc");
  const limit = readInt(cmd, "limit", 0, 9999, 0);
  if (limit.code) {
    return { spec: null, code: limit.code };
  }
  spec.limit = limit.value;
  return { spec, code: null };
}

function matches(piece, spec) {
  if (spec.row !== null && piece.row !== spec.row) {
    return false;
  }
  if (spec.col !== null && piece.col !== spec.col) {
    return false;
  }
  if (spec.state !== "any" && piece.state() !== spec.state) {
    return false;
  }
  if (spec.minfit !== null && piece.fit < spec.minfit) {
    return false;
  }
  return true;
}

function primaryKey(piece, field) {
  if (field === "fit") {
    return piece.fit;
  }
  if (field === "rot") {
    return piece.rot;
  }
  if (field === "slot") {
    return [piece.row, piece.col];
  }
  return piece.id;
}

function compare(left, right, field, descending) {
  const a = primaryKey(left, field);
  const b = primaryKey(right, field);
  let unequal = a !== b;
  if (field === "slot" && a[0] === b[0] && a[1] === b[1]) {
    unequal = false;
  } else if (field === "slot") {
    unequal = a[0] !== b[0] ? true : a[1] !== b[1];
  }
  if (unequal) {
    if (field === "slot") {
      const first = a[0] === b[0] ? a[1] - b[1] : a[0] - b[0];
      return descending ? -Math.sign(first) : Math.sign(first);
    }
    return descending ? Math.sign(b - a) : Math.sign(a - b);
  }
  return left.id - right.id;
}

function filterPieces(repo, spec) {
  const results = repo.pieces().filter((piece) => matches(piece, spec));
  results.sort((left, right) => compare(left, right, spec.sort, spec.order === "desc"));
  return spec.limit > 0 ? results.slice(0, spec.limit) : results;
}

module.exports = { parseSpec, matches, primaryKey, compare, filterPieces };
