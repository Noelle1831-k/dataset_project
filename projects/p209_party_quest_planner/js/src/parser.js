"use strict";

const NAME_RE = /^[A-Za-z_][A-Za-z0-9_]{0,23}$/;
const TAG_RE = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const ROLES = ["TANK", "HEAL", "DPS", "SCOUT"];
const MAX_ID = 1000000;
const MAX_POWER = 1000;
const MAX_DIFFICULTY = 100;
const MAX_DEADLINE = 1000000;
const MAX_TICKS = 1000;
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text.charAt(0) === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let digits = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    digits += 1;
  }
  if (digits > 10) {
    return null;
  }
  const value = Number(text);
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function validName(text) {
  return NAME_RE.test(text);
}

function validTag(text) {
  return TAG_RE.test(text);
}

function roleIndex(text) {
  const upper = text.toUpperCase();
  for (let i = 0; i < ROLES.length; i += 1) {
    if (ROLES[i] === upper) {
      return i;
    }
  }
  return -1;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = {
  NAME_RE,
  TAG_RE,
  ROLES,
  MAX_ID,
  MAX_POWER,
  MAX_DIFFICULTY,
  MAX_DEADLINE,
  MAX_TICKS,
  INT_LIMIT,
  tokenize,
  parseInteger,
  validName,
  validTag,
  roleIndex,
  inRange
};
