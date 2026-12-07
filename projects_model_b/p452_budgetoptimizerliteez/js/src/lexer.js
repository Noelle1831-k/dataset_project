"use strict";

const ID_RE = /^[A-Za-z0-9_]{1,24}$/;
const CAT_RE = /^[A-Za-z0-9_-]{1,16}$/;
const MAX_LIMIT = 1000000000;
const MAX_AMOUNT = 1000000000;
const MAX_USAGE = 1000000;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseUint(text, maximum) {
  if (typeof text !== "string" || !/^[0-9]+$/.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value > maximum) {
    throw new LexError("ARG");
  }
  return value;
}

function parseId(text) {
  if (!ID_RE.test(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function parseCategory(text) {
  if (!CAT_RE.test(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function parseArgs(tokens, allowed) {
  const values = {};
  for (const token of tokens) {
    const first = token.indexOf("=");
    if (first <= 0 || first !== token.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, first);
    const value = token.slice(first + 1);
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(values, key)) {
      throw new LexError("SYNTAX");
    }
    values[key] = value;
  }
  return values;
}

function requireKeys(values, keys) {
  for (const key of keys) {
    if (values[key] === undefined) {
      throw new LexError("ARG");
    }
  }
  return values;
}

module.exports = {
  LexError,
  MAX_LIMIT,
  MAX_AMOUNT,
  MAX_USAGE,
  tokenize,
  parseUint,
  parseId,
  parseCategory,
  parseArgs,
  requireKeys,
};
