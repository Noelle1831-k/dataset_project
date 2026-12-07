"use strict";

const INT_MIN = -2147483648;
const INT_MAX = 2147483647;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(token) {
  if (token === null || token === undefined) {
    return null;
  }
  const size = token.length;
  if (size === 0) {
    return null;
  }
  let start = 0;
  let sign = 1;
  const first = token.charAt(0);
  if (first === "-") {
    sign = -1;
    start = 1;
  } else if (first === "+") {
    start = 1;
  }
  if (start === size) {
    return null;
  }
  let value = 0;
  for (let i = start; i < size; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_MAX) {
      return null;
    }
  }
  value = value * sign;
  if (value < INT_MIN) {
    return null;
  }
  return value;
}

function intArgs(args, count) {
  if (args.length !== count) {
    return null;
  }
  const values = [];
  for (let i = 0; i < args.length; i += 1) {
    const value = parseInteger(args[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

module.exports = { tokenize, parseInteger, intArgs, INT_MIN, INT_MAX };
