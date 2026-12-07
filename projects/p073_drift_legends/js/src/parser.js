"use strict";

const INT_LIMIT = 2000000000;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === "") {
    return null;
  }
  let sign = 1;
  let index = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    if (tok[0] === "-") {
      sign = -1;
    }
    index = 1;
  }
  if (index >= tok.length) {
    return null;
  }
  let value = 0;
  while (index < tok.length) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      value = INT_LIMIT;
    }
    index += 1;
  }
  return sign * value;
}

function parseIntegers(tokens) {
  const values = [];
  for (const tok of tokens) {
    const parsed = parseInteger(tok);
    if (parsed === null) {
      return null;
    }
    values.push(parsed);
  }
  return values;
}

function inRange(value, low, high) {
  return low <= value && value <= high;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = { INT_LIMIT, tokenize, parseInteger, parseIntegers, inRange, clamp };
