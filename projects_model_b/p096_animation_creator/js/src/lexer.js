"use strict";

const NAME_RE = /^[a-z][a-z0-9_-]{0,31}$/;
const EASINGS = ["linear", "ease_in", "ease_out", "ease_in_out"];
const SORTS = ["frame", "value", "track"];
const ORDERS = ["asc", "desc"];
const METRICS = ["count", "span", "mean", "score"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function decodeArgs(tokens) {
  const args = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      throw new LexError("ARG");
    }
    const key = token.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
    args[key] = token.slice(at + 1);
  }
  return args;
}

function requireKeys(args, allowed, required) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
  for (const key of required) {
    if (args[key] === undefined) {
      throw new LexError("MISSING");
    }
  }
}

function decodeInt(text, low, high) {
  if (!/^-?\d+$/.test(text)) {
    throw new LexError("RANGE");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function decodeName(text) {
  if (!NAME_RE.test(text)) {
    throw new LexError("NAME");
  }
  return text;
}

function decodeEnum(text, choices) {
  if (!choices.includes(text)) {
    throw new LexError("ARG");
  }
  return text;
}

module.exports = {
  LexError, tokenize, decodeArgs, requireKeys, decodeInt, decodeName,
  decodeEnum, EASINGS, SORTS, ORDERS, METRICS
};
