"use strict";

const ID_MAX = 16;
const CATEGORY_MAX = 24;
const AMOUNT_MAX = 100000000;
const BUDGET_MAX = 1000000000;

class ProtocolError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
  }
}

function parseName(text, maximum, label) {
  if (!text || text.length > maximum) {
    throw new ProtocolError("DOMAIN", label);
  }
  if (!/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new ProtocolError("DOMAIN", label);
  }
  return text;
}

function parseInteger(text, low, high, label) {
  if (!text || !/^-?[0-9]+$/.test(text)) {
    throw new ProtocolError("ARGS", label);
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value < low || value > high) {
    throw new ProtocolError("DOMAIN", label);
  }
  return value;
}

function requireArity(args, expected) {
  if (args.length !== expected) {
    throw new ProtocolError("ARGS", "arity");
  }
  return args;
}

function decodeLine(raw) {
  const parts = raw.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return null;
  }
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

module.exports = {
  ID_MAX,
  CATEGORY_MAX,
  AMOUNT_MAX,
  BUDGET_MAX,
  ProtocolError,
  parseName,
  parseInteger,
  requireArity,
  decodeLine,
};
