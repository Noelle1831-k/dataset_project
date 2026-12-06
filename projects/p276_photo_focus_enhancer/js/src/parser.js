"use strict";

function parseLine(line) {
  const text = line.trim();
  if (!text || text.startsWith("#")) {
    return null;
  }
  const parts = text.split(/\s+/);
  return { cmd: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseIntStrict(token) {
  if (!token) {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    if (token.length === 1) {
      return null;
    }
    start = 1;
  }
  for (let i = start; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < -1000000000 || value > 1000000000) {
    return null;
  }
  return value;
}

function parseInts(args, count) {
  if (args.length !== count) {
    return null;
  }
  const values = [];
  for (const token of args) {
    const value = parseIntStrict(token);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function validId(token) {
  if (token.length < 1 || token.length > 16) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (!((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_")) {
      return false;
    }
  }
  return true;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = { parseLine, parseIntStrict, parseInts, validId, inRange };
