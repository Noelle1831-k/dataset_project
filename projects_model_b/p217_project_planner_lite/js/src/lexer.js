"use strict";

const CMD_MAX = 16;
const ARG_MAX = 8;
const VALUE_MAX = 47;
const ID_RE = /^[A-Za-z0-9_-]{1,24}$/;
const TITLE_RE = /^[A-Za-z0-9_.:-]{1,40}$/;
const INT_RE = /^[+-]?[0-9]{1,12}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) {
    throw new LexError("EMPTY");
  }
  if (parts[0].length > CMD_MAX) {
    throw new LexError("BAD_TOKEN");
  }
  const cmd = parts[0].toUpperCase();
  const pairs = [];
  for (const part of parts.slice(1)) {
    if (part.length > VALUE_MAX + 17) {
      throw new LexError("BAD_ARG");
    }
    const eq = part.indexOf("=");
    if (eq < 0) {
      throw new LexError("SYNTAX");
    }
    const key = part.slice(0, eq);
    const val = part.slice(eq + 1);
    if (key.length === 0 || val.length === 0 || key.length > 16) {
      throw new LexError("SYNTAX");
    }
    pairs.push([key.toLowerCase(), val]);
    if (pairs.length > ARG_MAX) {
      throw new LexError("BAD_ARG");
    }
  }
  return { cmd, pairs };
}

function collect(pairs, allowed) {
  const args = {};
  for (const [key, val] of pairs) {
    if (!allowed.includes(key)) {
      throw new LexError("BAD_ARG");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("BAD_ARG");
    }
    args[key] = val;
  }
  return args;
}

function requireArgs(args, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("MISSING_ARG");
    }
  }
}

function decodeInt(raw, lo, hi) {
  if (!INT_RE.test(raw)) {
    throw new LexError("BAD_INT");
  }
  const value = parseInt(raw, 10);
  if (value < lo || value > hi) {
    throw new LexError("RANGE");
  }
  return value;
}

function validId(raw) {
  if (!ID_RE.test(raw)) {
    throw new LexError("BAD_TOKEN");
  }
  return raw;
}

function validTitle(raw) {
  if (!TITLE_RE.test(raw)) {
    throw new LexError("BAD_TOKEN");
  }
  return raw;
}

module.exports = { LexError, tokenize, collect, requireArgs, decodeInt, validId, validTitle };
