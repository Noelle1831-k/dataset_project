"use strict";

const MIN_ID = 1;
const MAX_ID = 999999;
const MIN_SCORE = 0;
const MAX_SCORE = 1000;
const MIN_MINUTES = 0;
const MAX_MINUTES = 600;
const MIN_STAT = 0;
const MAX_STAT = 100;
const MIN_RANK = 1;
const MAX_RANK = 1000;
const MAX_ENTRIES = 5000;
const MAX_HISTORY = 200;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseInteger(token) {
  if (token === undefined || token === null) {
    throw new CommandError("ERR SYNTAX");
  }
  let body = token;
  if (body.startsWith("+")) {
    body = body.slice(1);
  }
  if (body.length === 0) {
    throw new CommandError("ERR ARG");
  }
  let idx = 0;
  while (idx < body.length) {
    if (!isDigit(body[idx])) {
      throw new CommandError("ERR ARG");
    }
    idx += 1;
  }
  return Number(body);
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value < low || value > high) {
    throw new CommandError("ERR RANGE");
  }
  return value;
}

function parseWord(token, code, maxLen, digits) {
  if (token === undefined || token.length < 1 || token.length > maxLen) {
    throw new CommandError(code);
  }
  let idx = 0;
  while (idx < token.length) {
    const ch = token[idx];
    if (ch >= "a" && ch <= "z") {
      idx += 1;
      continue;
    }
    if (digits && isDigit(ch)) {
      idx += 1;
      continue;
    }
    throw new CommandError(code);
  }
  return token;
}

function expectArity(tokens, count) {
  if (tokens.length !== count) {
    throw new CommandError("ERR SYNTAX");
  }
}

function splitTokens(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

module.exports = {
  CommandError,
  MIN_ID,
  MAX_ID,
  MIN_SCORE,
  MAX_SCORE,
  MIN_MINUTES,
  MAX_MINUTES,
  MIN_STAT,
  MAX_STAT,
  MIN_RANK,
  MAX_RANK,
  MAX_ENTRIES,
  MAX_HISTORY,
  parseInteger,
  parseBounded,
  parseWord,
  expectArity,
  splitTokens,
};
