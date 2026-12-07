"use strict";

const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const INT_PATTERN = /^[+-]?[0-9]+$/;
const TOKEN_PATTERN = /^[A-Za-z][A-Za-z0-9_-]{0,31}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitCommand(raw) {
  const pieces = raw.trim().split(/\s+/).filter((piece) => piece.length > 0);
  if (pieces.length === 0) {
    throw new LexError("SYNTAX");
  }
  return [pieces[0].toUpperCase(), pieces.slice(1)];
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key.length === 0 || value.length === 0 || Object.hasOwn(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function parseInteger(text, low, high) {
  if (!INT_PATTERN.test(text)) {
    throw new LexError("BAD_ARG");
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BOUNDS");
  }
  return value;
}

function parseId(text) {
  if (!ID_PATTERN.test(text)) {
    throw new LexError("BAD_ARG");
  }
  return text;
}

function parseToken(text) {
  if (!TOKEN_PATTERN.test(text)) {
    throw new LexError("BAD_ARG");
  }
  return text;
}

function requireFields(fields, names) {
  for (const name of names) {
    if (!Object.hasOwn(fields, name)) {
      throw new LexError("BAD_ARG");
    }
  }
  return fields;
}

function optionalInteger(fields, name, fallback, low, high) {
  if (!Object.hasOwn(fields, name)) {
    return fallback;
  }
  return parseInteger(fields[name], low, high);
}

function optionalToken(fields, name, fallback, allowed) {
  if (!Object.hasOwn(fields, name)) {
    return fallback;
  }
  const value = parseToken(fields[name]);
  if (allowed && !allowed.includes(value)) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

module.exports = {
  LexError,
  splitCommand,
  parseFields,
  parseInteger,
  parseId,
  parseToken,
  requireFields,
  optionalInteger,
  optionalToken,
};
