"use strict";

const ID_MAX_LEN = 16;
const MAX_CARS = 64;
const MAX_TRACKS = 32;
const MAX_LAPS = 1024;
const INT_LIMIT = 100000000;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function commandName(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  return tokens[0].toUpperCase();
}

function isIdChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return ch === "_";
}

function isValidId(text) {
  if (typeof text !== "string") {
    return false;
  }
  if (text.length === 0 || text.length > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isIdChar(text[i])) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  const body = text.trim();
  if (body.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  if (body[0] === "-" || body[0] === "+") {
    if (body[0] === "-") {
      sign = -1;
    }
    pos = 1;
  }
  if (pos >= body.length) {
    return null;
  }
  let value = 0;
  while (pos < body.length) {
    const ch = body[pos];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    pos += 1;
  }
  return sign * value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function parseIntArg(tokens, index, low, high) {
  if (index >= tokens.length) {
    return { value: 0, error: "ERR ARGS" };
  }
  const parsed = parseIntStrict(tokens[index]);
  if (parsed === null) {
    return { value: 0, error: "ERR ARGS" };
  }
  if (!inRange(parsed, low, high)) {
    return { value: 0, error: "ERR RANGE" };
  }
  return { value: parsed, error: null };
}

function parseIdArg(tokens, index) {
  if (index >= tokens.length) {
    return { id: null, error: "ERR ARGS" };
  }
  const raw = tokens[index];
  if (!isValidId(raw)) {
    return { id: null, error: "ERR ARGS" };
  }
  return { id: raw, error: null };
}

module.exports = {
  ID_MAX_LEN,
  MAX_CARS,
  MAX_TRACKS,
  MAX_LAPS,
  INT_LIMIT,
  tokenize,
  commandName,
  isIdChar,
  isValidId,
  parseIntStrict,
  inRange,
  parseIntArg,
  parseIdArg,
};
