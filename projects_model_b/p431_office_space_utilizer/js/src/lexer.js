"use strict";

const IDENT_PATTERN = /^[A-Za-z0-9_-]+$/;
const INT_PATTERN = /^[-+]?[0-9]+$/;
const MAX_IDENT = 32;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function validIdentifier(value) {
  return value.length > 0 && value.length <= MAX_IDENT && IDENT_PATTERN.test(value);
}

function parseInteger(token, low, high) {
  if (!INT_PATTERN.test(token)) {
    throw new LexError("BAD_INT");
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value)) {
    throw new LexError("BAD_INT");
  }
  if (low !== undefined && value < low) {
    throw new LexError("BAD_INT");
  }
  if (high !== undefined && value > high) {
    throw new LexError("BAD_INT");
  }
  return value;
}

function parseKeyValues(tokens) {
  const fields = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new LexError("SYNTAX");
    }
    const [key, value] = pieces;
    if (key.length === 0 || value.length === 0 || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("BAD_FIELD");
    }
    fields[key] = value;
  }
  return fields;
}

function ensureArity(args, minimum, maximum) {
  if (args.length < minimum || args.length > maximum) {
    throw new LexError("SYNTAX");
  }
}

module.exports = { LexError, tokenize, validIdentifier, parseInteger, parseKeyValues, ensureArity };
