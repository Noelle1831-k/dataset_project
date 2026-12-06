"use strict";

const TIERS = ["A", "B", "C"];
const FIELDS = ["name", "tier", "score", "spend"];
const MAX_NAME = 32;
const MAX_SCORE = 1000;
const MAX_SPEND = 100000000;
const MAX_DELTA = 500;
const MAX_ID = 1000000000;

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG = "ERR ARG";
const ERR_RANGE = "ERR RANGE";

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i++) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === null || text === undefined || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  let index = start;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    index += 1;
  }
  return Number(text);
}

function parseUint(text) {
  const value = parseInteger(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text === null || text === undefined || text.length === 0 || text.length > MAX_NAME) {
    return false;
  }
  for (let index = 0; index < text.length; index++) {
    const code = text.charCodeAt(index);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (alpha || digit) {
      continue;
    }
    if (text[index] === "_" || text[index] === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validTier(text) {
  return TIERS.indexOf(text) >= 0;
}

function validField(text) {
  return FIELDS.indexOf(text) >= 0;
}

function inRange(value, low, high) {
  return value !== null && value !== undefined && value >= low && value <= high;
}

function parseAdd(tokens) {
  if (tokens.length !== 6) {
    return { error: ERR_SYNTAX, value: null };
  }
  const id = parseUint(tokens[1]);
  const score = parseUint(tokens[4]);
  const spend = parseUint(tokens[5]);
  const name = tokens[2];
  const tier = tokens[3];
  if (id === null || score === null || spend === null) {
    return { error: ERR_ARG, value: null };
  }
  if (!validName(name) || !validTier(tier)) {
    return { error: ERR_ARG, value: null };
  }
  if (!inRange(id, 1, MAX_ID)) {
    return { error: ERR_RANGE, value: null };
  }
  if (!inRange(score, 0, MAX_SCORE) || !inRange(spend, 0, MAX_SPEND)) {
    return { error: ERR_RANGE, value: null };
  }
  return { error: null, value: { id, name, tier, score, spend } };
}

function parseUpdate(tokens) {
  if (tokens.length !== 4) {
    return { error: ERR_SYNTAX, value: null };
  }
  const id = parseUint(tokens[1]);
  const field = tokens[2];
  const raw = tokens[3];
  if (id === null || !validField(field)) {
    return { error: ERR_ARG, value: null };
  }
  if (!inRange(id, 1, MAX_ID)) {
    return { error: ERR_RANGE, value: null };
  }
  if (field === "name") {
    if (!validName(raw)) {
      return { error: ERR_ARG, value: null };
    }
    return { error: null, value: { id, field, value: raw } };
  }
  if (field === "tier") {
    if (!validTier(raw)) {
      return { error: ERR_ARG, value: null };
    }
    return { error: null, value: { id, field, value: raw } };
  }
  const number = parseUint(raw);
  if (number === null) {
    return { error: ERR_ARG, value: null };
  }
  const limit = field === "score" ? MAX_SCORE : MAX_SPEND;
  if (!inRange(number, 0, limit)) {
    return { error: ERR_RANGE, value: null };
  }
  return { error: null, value: { id, field, value: number } };
}

function parseReview(tokens) {
  if (tokens.length !== 3) {
    return { error: ERR_SYNTAX, value: null };
  }
  const id = parseUint(tokens[1]);
  const delta = parseInteger(tokens[2]);
  if (id === null || delta === null) {
    return { error: ERR_ARG, value: null };
  }
  if (!inRange(id, 1, MAX_ID)) {
    return { error: ERR_RANGE, value: null };
  }
  if (!inRange(delta, -MAX_DELTA, MAX_DELTA)) {
    return { error: ERR_RANGE, value: null };
  }
  return { error: null, value: { id, delta } };
}

function parseId(text) {
  const id = parseUint(text);
  if (id === null) {
    return { error: ERR_ARG, value: null };
  }
  if (!inRange(id, 1, MAX_ID)) {
    return { error: ERR_RANGE, value: null };
  }
  return { error: null, value: id };
}

function parseTop(tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return { error: ERR_SYNTAX, value: null };
  }
  const limit = parseUint(tokens[1]);
  if (limit === null) {
    return { error: ERR_ARG, value: null };
  }
  if (!inRange(limit, 1, MAX_ID)) {
    return { error: ERR_RANGE, value: null };
  }
  let tier = null;
  if (tokens.length === 3) {
    if (!validTier(tokens[2])) {
      return { error: ERR_ARG, value: null };
    }
    tier = tokens[2];
  }
  return { error: null, value: { limit, tier } };
}

function parseList(tokens) {
  if (tokens.length !== 2) {
    return { error: ERR_SYNTAX, value: null };
  }
  if (!validTier(tokens[1])) {
    return { error: ERR_ARG, value: null };
  }
  return { error: null, value: tokens[1] };
}

function parseAlerts(tokens) {
  if (tokens.length !== 1) {
    return { error: ERR_SYNTAX, value: null };
  }
  return { error: null, value: null };
}

module.exports = {
  TIERS,
  MAX_SCORE,
  ERR_SYNTAX,
  ERR_ARG,
  ERR_RANGE,
  tokenize,
  parseInteger,
  parseUint,
  validName,
  validTier,
  validField,
  inRange,
  parseAdd,
  parseUpdate,
  parseReview,
  parseId,
  parseTop,
  parseList,
  parseAlerts,
};
