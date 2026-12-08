"use strict";

const ARITY = {
  INIT: 3,
  REGISTER: 5,
  RUN: 6,
  TUNE: 4,
  INSPECT: 2,
  FILTER: 3,
  LEADERBOARD: 2,
  STATS: 1,
  ROLLBACK: 2,
  EXIT: 1,
  QUIT: 1,
};

const INT64_LIMIT = 1e18;
const TOKEN_LIMIT = 64;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(token, lo, hi) {
  let body = token;
  if (token.startsWith("-")) {
    body = token.slice(1);
  } else if (token.startsWith("+")) {
    throw new LexError("ARG");
  }
  if (body.length === 0 || body.length > 19) {
    throw new LexError("ARG");
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw new LexError("ARG");
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > INT64_LIMIT) {
    throw new LexError("ARG");
  }
  if (value < lo || value > hi) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseUnsigned(token, lo, hi) {
  if (token.startsWith("-") || token.startsWith("+")) {
    throw new LexError("ARG");
  }
  return parseInteger(token, lo, hi);
}

function validDriverId(token) {
  if (!token || token.length > 8) {
    return false;
  }
  if (token[0] < "A" || token[0] > "Z") {
    return false;
  }
  for (let index = 1; index < token.length; index += 1) {
    const ch = token[index];
    const alpha = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function requireDriverId(token) {
  if (!validDriverId(token)) {
    throw new LexError("ARG");
  }
  return token;
}

function checkArity(tokens) {
  if (tokens.length > TOKEN_LIMIT) {
    throw new LexError("SYNTAX");
  }
  const head = tokens[0];
  const want = ARITY[head];
  if (want !== undefined && tokens.length !== want) {
    throw new LexError("SYNTAX");
  }
  return head;
}

module.exports = {
  ARITY,
  LexError,
  tokenize,
  parseInteger,
  parseUnsigned,
  validDriverId,
  requireDriverId,
  checkArity,
};
