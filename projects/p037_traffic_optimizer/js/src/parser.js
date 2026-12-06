"use strict";

const VALID_MODES = ["fastest", "shortest", "balanced"];

function parseLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return null;
  }
  const parts = stripped.split(/\s+/);
  return { command: parts[0], args: parts.slice(1) };
}

function parseIntToken(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (token[0] === "-" || token[0] === "+") {
    if (token[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < token.length; i += 1) {
    const ch = token.charCodeAt(i);
    if (ch < 48 || ch > 57) {
      return null;
    }
    value = value * 10 + (ch - 48);
  }
  return sign * value;
}

function parseInts(args) {
  const values = [];
  for (let i = 0; i < args.length; i += 1) {
    const number = parseIntToken(args[i]);
    if (number === null) {
      return null;
    }
    values.push(number);
  }
  return values;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function validMode(mode) {
  return VALID_MODES.indexOf(mode) >= 0;
}

function argumentCount(args, expected) {
  return args.length === expected;
}

module.exports = {
  VALID_MODES,
  parseLine,
  parseIntToken,
  parseInts,
  inRange,
  validMode,
  argumentCount,
};
