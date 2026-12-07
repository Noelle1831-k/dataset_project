"use strict";

const MAX_TIME = 1000000;
const MAX_SCORE = 10000;
const MAX_ID = 1000000000;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function requireCount(items, expected) {
  if (items.length !== expected) {
    throw new CommandError("ERR SYNTAX");
  }
}

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text.trim())) {
    throw new CommandError("ERR ARG");
  }
  const value = Number(text.trim());
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError("ERR ARG");
  }
  return value;
}

function parseEventArgs(items) {
  requireCount(items, 5);
  const ident = parseIntStrict(items[1], 1, MAX_ID);
  const start = parseIntStrict(items[2], 0, MAX_TIME);
  const end = parseIntStrict(items[3], 0, MAX_TIME);
  const score = parseIntStrict(items[4], 0, MAX_SCORE);
  if (start >= end) {
    throw new CommandError("ERR ARG");
  }
  return { ident, start, end, score };
}

module.exports = {
  MAX_TIME,
  MAX_SCORE,
  MAX_ID,
  CommandError,
  tokens,
  requireCount,
  parseIntStrict,
  parseEventArgs,
};
