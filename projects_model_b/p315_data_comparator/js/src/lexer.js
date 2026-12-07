"use strict";

const MAX_ID_LEN = 24;
const ID_RE = /^[A-Za-z0-9_]+$/;
const INT_RE = /^-?[0-9]+$/;
const UINT_RE = /^[0-9]+$/;

class DecodeError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const clean = line.replace(/\r/g, " ").trim();
  if (clean.length === 0) return [];
  return clean.split(/[ \t]+/);
}

function isValidId(text) {
  return text.length >= 1 && text.length <= MAX_ID_LEN && ID_RE.test(text);
}

function parseInteger(text, low, high) {
  if (!INT_RE.test(text)) throw new DecodeError("VALUE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new DecodeError("RANGE");
  }
  return value;
}

function parseUnsigned(text, low, high) {
  if (!UINT_RE.test(text)) throw new DecodeError("RANGE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new DecodeError("RANGE");
  }
  return value;
}

function decodeColumns(token, ncols) {
  const parts = token.split(",");
  if (parts.length !== ncols) throw new DecodeError("SHAPE");
  return parts.map((part) => parseInteger(part, -1000000000, 1000000000));
}

function normalizeCommand(text) {
  return text.toUpperCase();
}

module.exports = {
  DecodeError,
  tokenize,
  isValidId,
  parseInteger,
  parseUnsigned,
  decodeColumns,
  normalizeCommand,
};
