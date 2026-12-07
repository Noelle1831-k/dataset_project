"use strict";

// Tokenizer and typed argument decoders for the efficiency protocol.

const MAX_ID_LEN = 16;
const MAX_INT = 100000;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isValidId(text) {
  if (typeof text !== "string") return false;
  if (text.length === 0 || text.length > MAX_ID_LEN) return false;
  for (const ch of text) {
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")
      || (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) return false;
  }
  return true;
}

function tokenizeLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts[0] === "") throw new ParseError("SYNTAX");
  const command = parts[0].toUpperCase();
  const fields = {};
  const seen = new Set();
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const cut = token.indexOf("=");
    if (cut <= 0 || token.indexOf("=", cut + 1) >= 0) throw new ParseError("SYNTAX");
    const key = token.slice(0, cut);
    const value = token.slice(cut + 1);
    if (value === "" || seen.has(key)) throw new ParseError("SYNTAX");
    seen.add(key);
    fields[key] = value;
  }
  return { command, fields };
}

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    throw new ParseError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) throw new ParseError("RANGE");
  if (value < low || value > high) throw new ParseError("RANGE");
  return value === 0 ? 0 : value;
}

function requireField(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new ParseError("ARG");
  return fields[key];
}

function requireInt(fields, key, low, high) {
  return parseIntStrict(requireField(fields, key), low, high);
}

function optionalInt(fields, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) return fallback;
  return parseIntStrict(fields[key], low, high);
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new ParseError("ARG");
  }
}

module.exports = {
  MAX_ID_LEN,
  MAX_INT,
  ParseError,
  isValidId,
  tokenizeLine,
  parseIntStrict,
  requireField,
  requireInt,
  optionalInt,
  rejectUnknown,
};
