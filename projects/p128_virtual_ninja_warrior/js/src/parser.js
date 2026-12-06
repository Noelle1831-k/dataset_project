"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  const tokens = [];
  for (const part of trimmed.split(" ")) {
    if (part !== "") {
      tokens.push(part);
    }
  }
  return tokens;
}

function parse_int(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  return Number(text);
}

function parse_args(tokens, count) {
  if (tokens.length !== count + 1) {
    return null;
  }
  const values = [];
  for (let index = 1; index <= count; index += 1) {
    const value = parse_int(tokens[index]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function in_range(value, low, high) {
  return value !== null && low <= value && value <= high;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  } else if (value > high) {
    return high;
  }
  return value;
}

module.exports = { tokenize, parse_int, parse_args, in_range, clamp };
