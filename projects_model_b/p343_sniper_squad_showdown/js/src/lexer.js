"use strict";

const LIMITS = {
  MIN_SKILL: 1,
  MAX_SKILL: 100,
  MIN_STEALTH: 0,
  MAX_STEALTH: 100,
  MIN_RANGE: 100,
  MAX_RANGE: 2000,
  MIN_DISTANCE: 50,
  MAX_DISTANCE: 2500,
  MAX_STEPS: 4096,
  ID_MIN_LEN: 2,
  ID_MAX_LEN: 20,
};

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseField(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) {
    return null;
  }
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (key.length === 0 || value.length === 0) {
    return null;
  }
  return [key, value];
}

function decodeFields(tokens) {
  const fields = {};
  const seen = {};
  for (const token of tokens) {
    const pair = parseField(token);
    if (pair === null) {
      return null;
    }
    const key = pair[0];
    if (seen[key] === true) {
      return null;
    }
    seen[key] = true;
    fields[key] = pair[1];
  }
  return fields;
}

function isIdentifier(value) {
  if (typeof value !== "string") {
    return false;
  }
  if (value.length < LIMITS.ID_MIN_LEN || value.length > LIMITS.ID_MAX_LEN) {
    return false;
  }
  for (const ch of value) {
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!isLower && !isUpper && !isDigit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseStrictInt(value) {
  if (typeof value !== "string" || value.length === 0) {
    return null;
  }
  if (/^[+-]?[0-9]+$/.test(value) === false) {
    return null;
  }
  const number = Number(value);
  if (Number.isSafeInteger(number) === false) {
    return null;
  }
  return number;
}

function boundedInt(value, low, high) {
  const number = parseStrictInt(value);
  if (number === null || number < low || number > high) {
    return null;
  }
  return number;
}

function canonicalCommand(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  return tokens[0].toUpperCase();
}

function isTerminator(tokens) {
  if (tokens.length !== 1) {
    return false;
  }
  const verb = tokens[0].toUpperCase();
  return verb === "EXIT" || verb === "QUIT";
}

module.exports = {
  LIMITS,
  tokenize,
  parseField,
  decodeFields,
  isIdentifier,
  parseStrictInt,
  boundedInt,
  canonicalCommand,
  isTerminator,
};
