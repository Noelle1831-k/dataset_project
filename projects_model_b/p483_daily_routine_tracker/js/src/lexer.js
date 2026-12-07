"use strict";

const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const NAME_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const KEY_PATTERN = /^[A-Za-z_][A-Za-z_]*$/;
const WEEKDAY_MASK = {
  MON: 1, TUE: 2, WED: 4, THU: 8, FRI: 16, SAT: 32, SUN: 64,
};

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenizeLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") return [];
  return trimmed.split(/\s+/);
}

function decodeArguments(tokens) {
  const args = Object.create(null);
  if (tokens.length > 17) throw new LexError("SYNTAX");
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!KEY_PATTERN.test(key)) throw new LexError("BAD_KEY");
    if (value === "") throw new LexError("BAD_VALUE");
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("DUPLICATE_ARG");
    }
    args[key] = value;
  }
  return args;
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw)) {
    throw new LexError("BAD_VALUE");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_VALUE");
  }
  return value;
}

function parseIdentifier(raw) {
  if (!raw || !ID_PATTERN.test(raw)) throw new LexError("BAD_ID");
  return raw;
}

function parseName(raw) {
  if (!raw || !NAME_PATTERN.test(raw)) throw new LexError("BAD_VALUE");
  return raw;
}

function parseDays(raw) {
  if (!raw) throw new LexError("BAD_DAYS");
  let mask = 0;
  for (const part of raw.split(",")) {
    if (!Object.prototype.hasOwnProperty.call(WEEKDAY_MASK, part)) {
      throw new LexError("BAD_DAYS");
    }
    const bit = WEEKDAY_MASK[part];
    if ((mask & bit) !== 0) throw new LexError("BAD_DAYS");
    mask |= bit;
  }
  if (mask === 0) throw new LexError("BAD_DAYS");
  return mask;
}

function requireKeys(args, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("MISSING_ARG");
    }
  }
}

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("BAD_KEY");
  }
}

function createLexer() {
  return { tokenizeLine, decodeArguments, parseInteger, parseIdentifier,
    parseName, parseDays, requireKeys, rejectUnknown };
}

module.exports = { createLexer, LexError };
