"use strict";

// Physical body entities, limits and invariant checks.
const ST_OK = 0;
const ST_BAD_ARG = 1;
const ST_NOT_FOUND = 2;
const ST_EMPTY = 3;
const ST_DUP_ID = 4;
const ST_CAPACITY = 5;
const ST_RANGE = 6;
const ST_UNKNOWN = 7;
const MAX_BODIES = 256;
const HISTORY_LIMIT = 64;
const FIELDS = ["mass", "x", "v", "q"];
const LIMITS = {
  mass: [1, 10000],
  x: [-1000000, 1000000],
  v: [-100000, 100000],
  q: [-1000, 1000],
};
const SAFE_V = 1000000;
const SAFE_X = 1000000000000;
const STATUS_NAMES = {
  1: "ARG",
  2: "NOT_FOUND",
  3: "JOURNAL_EMPTY",
  4: "DUP_ID",
  5: "CAPACITY",
  6: "RANGE",
  7: "UNKNOWN_CMD",
};

function fail(code, detail) {
  const error = new Error(detail);
  error.code = code;
  return error;
}

function checkField(name, value) {
  if (!Object.prototype.hasOwnProperty.call(LIMITS, name)) {
    throw fail(ST_BAD_ARG, "unknown field");
  }
  const bounds = LIMITS[name];
  if (!Number.isInteger(value) || value < bounds[0] || value > bounds[1]) {
    throw fail(ST_BAD_ARG, "field out of range");
  }
  return value;
}

function makeBody(ident, mass, x, v, q) {
  if (!ident) {
    throw fail(ST_BAD_ARG, "empty identifier");
  }
  return { ident, mass: checkField("mass", mass), x: checkField("x", x),
    v: checkField("v", v), q: checkField("q", q) };
}

function updateBody(body, changes) {
  if (Object.keys(changes).length === 0) {
    throw fail(ST_BAD_ARG, "no update fields");
  }
  FIELDS.forEach((name) => {
    if (Object.prototype.hasOwnProperty.call(changes, name)) {
      checkField(name, changes[name]);
    }
  });
  return Object.assign({}, body, changes);
}

function energy(body) {
  // Split the gram factor to keep every intermediate an exact safe integer.
  const square = body.v * body.v;
  const whole = Math.floor(body.mass / 1000) * square;
  const part = Math.floor((body.mass % 1000) * square / 1000);
  return whole + part;
}

function checkEvolved(x, v) {
  if (Math.abs(v) > SAFE_V || Math.abs(x) > SAFE_X) {
    throw fail(ST_RANGE, "step state range");
  }
  return { x, v };
}

function resolveStatus(code) {
  return STATUS_NAMES[code] || "ARG";
}

module.exports = {
  ST_OK, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP_ID, ST_CAPACITY,
  ST_RANGE, ST_UNKNOWN, MAX_BODIES, HISTORY_LIMIT, FIELDS, LIMITS,
  makeBody, updateBody, energy, checkEvolved, resolveStatus, fail,
};
