"use strict";

const INT_MAX = 2147483647;

function parseInteger(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = String(token).trim();
  if (text.length === 0) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  } else if (text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_MAX) {
      return null;
    }
  }
  return sign * value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseCoord(token) {
  return parseBounded(token, 1, 9);
}

function parseSymbol(token) {
  return parseBounded(token, 1, 9);
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function commandName(tokens) {
  return tokens.length === 0 ? "" : tokens[0].toUpperCase();
}

module.exports = {
  INT_MAX,
  parseInteger,
  parseBounded,
  parseCoord,
  parseSymbol,
  tokenize,
  commandName,
};
