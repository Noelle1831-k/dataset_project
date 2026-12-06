"use strict";

const FIELDS = ["dest", "year", "days", "rating", "cost"];
const INT_BOUNDS = {
  year: [1900, 2100],
  days: [1, 365],
  rating: [0, 100],
  cost: [0, 10000000]
};
const NAME_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^[+-]?[0-9]+$/;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(token) {
  if (typeof token !== "string" || !INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function validName(token, limit) {
  if (typeof token !== "string") {
    return false;
  }
  if (token.length < 1 || token.length > limit) {
    return false;
  }
  return NAME_RE.test(token);
}

function inBounds(field, value) {
  const range = INT_BOUNDS[field];
  return value >= range[0] && value <= range[1];
}

function validateAdd(argv) {
  if (argv.length !== 6) {
    return { trip: null, error: "ERR SYNTAX" };
  }
  const [id, dest, yearToken, daysToken, ratingToken, costToken] = argv;
  if (!validName(id, 16) || !validName(dest, 24)) {
    return { trip: null, error: "ERR DOMAIN" };
  }
  const year = parseIntStrict(yearToken);
  const days = parseIntStrict(daysToken);
  const rating = parseIntStrict(ratingToken);
  const cost = parseIntStrict(costToken);
  if (year === null || days === null || rating === null || cost === null) {
    return { trip: null, error: "ERR SYNTAX" };
  }
  const values = { year, days, rating, cost };
  for (const field of ["year", "days", "rating", "cost"]) {
    if (!inBounds(field, values[field])) {
      return { trip: null, error: "ERR DOMAIN" };
    }
  }
  return { trip: { id, dest, ...values }, error: null };
}

function validateField(field, token) {
  if (field === "dest") {
    if (!validName(token, 24)) {
      return { value: null, error: "ERR DOMAIN" };
    }
    return { value: token, error: null };
  }
  if (!FIELDS.includes(field) || !Object.prototype.hasOwnProperty.call(INT_BOUNDS, field)) {
    return { value: null, error: "ERR ARG" };
  }
  const value = parseIntStrict(token);
  if (value === null) {
    return { value: null, error: "ERR SYNTAX" };
  }
  if (!inBounds(field, value)) {
    return { value: null, error: "ERR DOMAIN" };
  }
  return { value, error: null };
}

module.exports = {
  FIELDS,
  INT_BOUNDS,
  tokenize,
  parseIntStrict,
  validName,
  inBounds,
  validateAdd,
  validateField
};
