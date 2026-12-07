"use strict";

const MAX_MONEY = 10000000000;
const NAME_RE = /^[A-Za-z0-9_-]{1,20}$/;
const INT_RE = /^[+-]?[0-9]{1,12}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntToken(text, low, high) {
  if (!INT_RE.test(text)) {
    throw new LexError("SYNTAX");
  }
  const value = Number.parseInt(text, 10);
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseName(text) {
  if (!NAME_RE.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text;
}

function parseKeyword(text, allowed) {
  const key = text.toLowerCase();
  if (!allowed.includes(key)) {
    throw new LexError("ARG");
  }
  return key;
}

function splitOptions(tokens, allowed) {
  const opts = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2) {
      throw new LexError("SYNTAX");
    }
    const key = parts[0].toLowerCase();
    if (!allowed.includes(key) || parts[1] === "") {
      throw new LexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(opts, key)) {
      throw new LexError("DUP");
    }
    opts[key] = parts[1];
  }
  return opts;
}

function decode(line) {
  const argv = tokenize(line);
  if (argv.length === 0) {
    throw new LexError("EMPTY");
  }
  return { verb: argv[0].toUpperCase(), args: argv.slice(1) };
}

module.exports = {
  MAX_MONEY,
  LexError,
  tokenize,
  parseIntToken,
  parseName,
  parseKeyword,
  splitOptions,
  decode,
};
