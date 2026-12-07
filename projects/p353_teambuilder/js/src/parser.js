"use strict";

const ROLES = ["FWD", "MID", "DEF", "GK"];
const ROLE_WEIGHT = { FWD: 3, MID: 2, DEF: 2, GK: 3 };
const MAX_NAME = 16;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseBounded(tok, lo, hi) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    return null;
  }
  if (tok[0] === "+") {
    start = 1;
    if (tok.length === 1) {
      return null;
    }
  }
  const digits = tok.length - start;
  if (digits < 1 || digits > 9) {
    return null;
  }
  for (let index = start; index < tok.length; index += 1) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(tok.slice(start), 10);
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function isRole(tok) {
  return ROLES.indexOf(tok) !== -1;
}

function isName(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > MAX_NAME) {
    return false;
  }
  for (let index = 0; index < tok.length; index += 1) {
    const ch = tok[index];
    const code = ch.charCodeAt(0);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (digit || upper || lower || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function clamp(value, lo, hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

module.exports = {
  ROLES,
  ROLE_WEIGHT,
  MAX_NAME,
  tokenize,
  parseBounded,
  isRole,
  isName,
  clamp,
};
