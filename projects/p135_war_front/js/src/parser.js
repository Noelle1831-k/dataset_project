"use strict";

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (value < -1000000000 || value > 1000000000) {
    return null;
  }
  return value;
}

function parseArgs(tokens, count) {
  if (tokens.length !== count + 1) {
    return null;
  }
  const values = [];
  for (let idx = 1; idx <= count; idx += 1) {
    const parsed = parseInteger(tokens[idx]);
    if (parsed === null) {
      return null;
    }
    values.push(parsed);
  }
  return values;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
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

module.exports = { tokenize, parseInteger, parseArgs, inRange, clamp };
