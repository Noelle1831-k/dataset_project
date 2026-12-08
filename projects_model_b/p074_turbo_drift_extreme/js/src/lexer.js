"use strict";

const MAX_IDENT = 12;
const IDENT_RE = /^[A-Za-z0-9_]{1,12}$/;
const INTEGER_RE = /^[+-]?[0-9]+$/;

class LexError extends Error {
  constructor(message) {
    super(message);
    this.name = "LexError";
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function isIdent(value) {
  return typeof value === "string" && IDENT_RE.test(value) && value.length <= MAX_IDENT;
}

function parseInteger(value, low, high) {
  if (typeof value !== "string" || !INTEGER_RE.test(value)) {
    throw new LexError("expected integer");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new LexError("integer out of range");
  }
  return number;
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new LexError("expected key=value");
    }
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("duplicate field");
    }
    fields[key] = value;
  }
  return fields;
}

function requireKeys(fields, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) throw new LexError("unknown field");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("missing field " + key);
    }
  }
  return fields;
}

module.exports = { LexError, tokenize, isIdent, parseInteger, parseFields, requireKeys };
