"use strict";

const ID_RE = /^[A-Za-z][A-Za-z0-9_-]{0,23}$/;
const NAME_RE = /^[A-Za-z0-9][A-Za-z0-9_-]{0,23}$/;
const INT_RE = /^[+-]?[0-9]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/[ \t]+/);
}

function decodeInt(raw, low, high) {
  if (!INT_RE.test(raw)) {
    throw new ParseError("ARG");
  }
  const value = Number(raw);
  if (!Number.isFinite(value) || value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function decodeId(raw) {
  if (!ID_RE.test(raw)) {
    throw new ParseError("ARG");
  }
  return raw;
}

function decodeName(raw) {
  if (!NAME_RE.test(raw)) {
    throw new ParseError("ARG");
  }
  return raw;
}

function decodePattern(raw) {
  const parts = raw.split(",");
  if (parts.length < 3 || parts.length > 12) {
    throw new ParseError("RANGE");
  }
  const steps = [];
  let total = 0;
  for (const part of parts) {
    if (!part || !/^[0-9]+$/.test(part)) {
      throw new ParseError("ARG");
    }
    const step = Number(part);
    if (step < 1 || step > 12) {
      throw new ParseError("RANGE");
    }
    steps.push(step);
    total += step;
  }
  if (total > 48) {
    throw new ParseError("RANGE");
  }
  return steps;
}

function decodeEnum(raw, allowed) {
  if (!allowed.includes(raw)) {
    throw new ParseError("ARG");
  }
  return raw;
}

function decodeFlag(raw) {
  return decodeInt(raw, 0, 1);
}

function decodeFields(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new ParseError("ARG");
    }
    const key = pieces[0];
    const value = pieces[1];
    if (!key || !value || !allowed.includes(key)) {
      throw new ParseError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ParseError("ARG");
    }
    fields[key] = value;
  }
  return fields;
}

module.exports = {
  ParseError,
  tokenize,
  decodeInt,
  decodeId,
  decodeName,
  decodePattern,
  decodeEnum,
  decodeFlag,
  decodeFields,
};
