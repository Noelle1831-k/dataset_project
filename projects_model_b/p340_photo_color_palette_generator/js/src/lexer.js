"use strict";

const HEX_RE = /^#?([0-9A-Fa-f]{6})$/;
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,32}$/;
const INT_RE = /^-?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenizeLine(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const args = {};
  for (const token of parts.slice(1)) {
    const split = token.indexOf("=");
    if (split < 1 || split === token.length - 1) throw new LexError("SYNTAX");
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
    args[key] = value;
  }
  return { verb: parts[0].toUpperCase(), args };
}

function parseInteger(raw, low, high, defaultValue) {
  if (raw === undefined) {
    if (defaultValue === undefined) throw new LexError("BAD_ARG");
    return defaultValue;
  }
  if (!INT_RE.test(raw)) throw new LexError("BAD_ARG");
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function argInteger(args, key, low, high, defaultValue) {
  return parseInteger(args[key], low, high, defaultValue);
}

function parseHex(raw) {
  const match = HEX_RE.exec(raw || "");
  if (!match) throw new LexError("BAD_ARG");
  return match[1].toUpperCase();
}

function validId(value) {
  return typeof value === "string" && ID_RE.test(value);
}

function validName(value) {
  return typeof value === "string" && NAME_RE.test(value);
}

function hexRgb(code) {
  return [
    parseInt(code.slice(0, 2), 16),
    parseInt(code.slice(2, 4), 16),
    parseInt(code.slice(4, 6), 16),
  ];
}

module.exports = {
  LexError, tokenizeLine, parseInteger, argInteger,
  parseHex, validId, validName, hexRgb,
};
