"use strict";

const MIN_SIZE = 6;
const MAX_SIZE = 10;
const MAX_ABS_INT = 1000000000;

function splitTokens(line) {
  const parts = line.trim().split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseIntStrict(token) {
  if (typeof token !== "string") {
    return null;
  }
  let body = token;
  let sign = 1;
  if (body.length > 0 && (body[0] === "+" || body[0] === "-")) {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > MAX_ABS_INT) {
      return null;
    }
  }
  value = sign * value;
  if (value < -MAX_ABS_INT || value > MAX_ABS_INT) {
    return null;
  }
  return value;
}

function validSize(value) {
  return value !== null && value >= MIN_SIZE && value <= MAX_SIZE;
}

function readCommand(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  MIN_SIZE,
  MAX_SIZE,
  splitTokens,
  parseIntStrict,
  validSize,
  readCommand,
};
