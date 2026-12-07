"use strict";

const MAX_INT = 1000000000000000;

function splitTokens(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(text) {
  if (text === undefined || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > MAX_INT) {
      return null;
    }
  }
  return sign * value;
}

function parseNonneg(text) {
  const value = parseInteger(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function arity(tokens, expected) {
  return tokens.length - 1 === expected;
}

function normalizeName(text) {
  return text.toUpperCase();
}

module.exports = {
  splitTokens,
  parseInteger,
  parseNonneg,
  commandOf,
  arity,
  normalizeName,
};
