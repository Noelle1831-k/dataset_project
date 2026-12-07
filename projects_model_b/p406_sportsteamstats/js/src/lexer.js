"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const NAME_RE = /^[A-Za-z0-9_.-]{1,24}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitCommand(raw) {
  const text = raw.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const mark = token.indexOf("=");
    if (mark < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, mark).toLowerCase();
    const value = token.slice(mark + 1);
    if (key.length === 0 || value.length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = value;
  }
  return pairs;
}

function parseInteger(text, low, high) {
  if (!/^-?\d+$/.test(text)) throw new LexError("BAD_TYPE");
  const value = parseInt(text, 10);
  if ((low !== undefined && value < low) || (high !== undefined && value > high)) {
    throw new LexError("RANGE");
  }
  return value;
}

function validateKeys(pairs, required, optional) {
  const allowed = new Set([...required, ...(optional || [])]);
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("ARG");
  }
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
}

function parseIdText(value) {
  if (!ID_RE.test(value)) throw new LexError("ARG");
  return value;
}

function parseNameText(value) {
  if (!NAME_RE.test(value)) throw new LexError("ARG");
  return value;
}

module.exports = {
  LexError,
  splitCommand,
  parsePairs,
  parseInteger,
  validateKeys,
  parseIdText,
  parseNameText,
};
