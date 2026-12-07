"use strict";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  return text.split(/\s+/);
}

function commandOf(tokens) {
  if (tokens === null || tokens.length === 0) {
    return null;
  }
  return tokens[0].toUpperCase();
}

function parseUint(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let text = token;
  if (text.charAt(0) === "+") {
    text = text.slice(1);
  }
  if (text === "") {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text.charAt(i);
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < 0) {
    return null;
  }
  return value;
}

function parseUintArgs(tokens, count, offset) {
  const start = offset === undefined ? 1 : offset;
  if (tokens === null || tokens.length !== count + start) {
    return null;
  }
  const values = [];
  for (let i = start; i < start + count; i += 1) {
    const value = parseUint(tokens[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function parsePositive(token) {
  const value = parseUint(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  tokenize,
  commandOf,
  parseUint,
  parseUintArgs,
  parsePositive,
  inRange,
};
