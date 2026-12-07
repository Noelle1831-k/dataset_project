"use strict";

const MAX_ID_LEN = 16;
const MAX_SEGMENTS = 16;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAsciiId(token) {
  if (token.length < 1 || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "A" && ch <= "Z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function requireId(token, code) {
  if (token === undefined || !isAsciiId(token)) {
    throw new CliError(code);
  }
  return token;
}

function parseRawInt(token) {
  if (token === undefined || !/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseIntStrict(token, low, high, code) {
  const value = parseRawInt(token);
  if (value === null || value < low || value > high) {
    throw new CliError(code);
  }
  return value;
}

function parseGears(tokens) {
  if (tokens.length < 1 || tokens.length > MAX_SEGMENTS) {
    throw new CliError("BAD_GEAR");
  }
  const gears = [];
  for (let i = 0; i < tokens.length; i += 1) {
    gears.push(parseIntStrict(tokens[i], 1, 6, "BAD_GEAR"));
  }
  return gears;
}

module.exports = {
  CliError,
  splitLine,
  isAsciiId,
  requireId,
  parseRawInt,
  parseIntStrict,
  parseGears,
  MAX_ID_LEN,
  MAX_SEGMENTS,
};
