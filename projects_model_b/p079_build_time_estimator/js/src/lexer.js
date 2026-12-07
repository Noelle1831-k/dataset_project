"use strict";

const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_-]{0,31}$/;
const BOUNDS = {
  modules: [1, 100000],
  loc: [0, 10000000],
  complexity: [1, 1000],
  team: [1, 100000],
};
const REQUIRED_FIELDS = ["modules", "loc", "complexity", "team"];
const FILTER_NAMES = ["status", "min_total", "max_total", "min_team", "max_team"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeId(raw) {
  if (typeof raw !== "string" || !ID_PATTERN.test(raw)) {
    return { value: null, error: "INVALID_ID" };
  }
  return { value: raw, error: null };
}

function decodeUint(raw) {
  if (typeof raw !== "string" || !/^\d+$/.test(raw)) {
    return { value: null, error: "BAD_VALUE" };
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) {
    return { value: null, error: "BAD_VALUE" };
  }
  return { value, error: null };
}

function decodeAssignments(tokens) {
  const fields = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
      return { fields: null, error: "BAD_SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, error: "DUP_FIELD" };
    }
    fields[key] = pieces[1];
  }
  return { fields, error: null };
}

function validateBuildFields(fields, required = false) {
  for (const key of Object.keys(fields)) {
    if (!Object.prototype.hasOwnProperty.call(BOUNDS, key)) {
      return "BAD_FIELD";
    }
  }
  if (required) {
    for (const key of REQUIRED_FIELDS) {
      if (!Object.prototype.hasOwnProperty.call(fields, key)) {
        return "MISSING_FIELD";
      }
    }
  }
  for (const key of Object.keys(fields)) {
    const decoded = decodeUint(String(fields[key]));
    if (decoded.error !== null) {
      return decoded.error;
    }
    const [low, high] = BOUNDS[key];
    if (decoded.value < low || decoded.value > high) {
      return "BAD_VALUE";
    }
    fields[key] = decoded.value;
  }
  return null;
}

function validateFilterFields(fields) {
  for (const key of Object.keys(fields)) {
    if (!FILTER_NAMES.includes(key)) {
      return "BAD_FIELD";
    }
  }
  if (Object.prototype.hasOwnProperty.call(fields, "status")) {
    const status = String(fields.status).toUpperCase();
    if (!["FAST", "NORMAL", "SLOW"].includes(status)) {
      return "BAD_VALUE";
    }
    fields.status = status;
  }
  for (const key of ["min_total", "max_total", "min_team", "max_team"]) {
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      const decoded = decodeUint(String(fields[key]));
      if (decoded.error !== null) {
        return decoded.error;
      }
      fields[key] = decoded.value;
    }
  }
  return null;
}

module.exports = {
  tokenize,
  decodeId,
  decodeUint,
  decodeAssignments,
  validateBuildFields,
  validateFilterFields,
};
