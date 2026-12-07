"use strict";

const INT_LIMIT = 1000000000;

function tokenizeLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
    if (token[0] === "-") {
      sign = -1;
    }
  }
  if (start === token.length) {
    return null;
  }
  let magnitude = 0;
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    magnitude = magnitude * 10 + (ch.charCodeAt(0) - 48);
    if (magnitude > INT_LIMIT) {
      return null;
    }
  }
  return sign * magnitude;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function readPositions(tokens, first, count) {
  if (tokens.length !== first + count) {
    return null;
  }
  const values = {};
  for (let offset = 0; offset < count; offset += 1) {
    const position = first + offset;
    const value = parseInteger(tokens[position]);
    if (value === null) {
      return null;
    }
    values[position] = value;
  }
  return values;
}

module.exports = {
  INT_LIMIT,
  tokenizeLine,
  parseInteger,
  inRange,
  readPositions,
};
