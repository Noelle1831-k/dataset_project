"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const text = line.trim();
  if (!text || text.startsWith("#")) return null;
  const parts = text.split(/\s+/);
  if (parts.length > 9) throw new LexError("SYNTAX");
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) throw new LexError("SYNTAX");
  const fields = {};
  for (const token of parts.slice(1)) {
    const at = token.indexOf("=");
    if (at < 1 || at === token.length - 1) throw new LexError("SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!/^[A-Za-z]+$/.test(key)) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("DUPLICATE");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function parseInteger(value, low, high) {
  if (typeof value !== "string" || value.length === 0) throw new LexError("BAD_ARG");
  const body = value[0] === "+" || value[0] === "-" ? value.slice(1) : value;
  if (!body || ![...body].every((ch) => ch >= "0" && ch <= "9")) {
    throw new LexError("BAD_ARG");
  }
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new LexError("BAD_ARG");
  }
  return number;
}

function parseId(value, limit = 24) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) {
    throw new LexError("BAD_ARG");
  }
  if (![...value].every((ch) => /[A-Za-z0-9_-]/.test(ch))) {
    throw new LexError("BAD_ARG");
  }
  return value.toLowerCase();
}

function requireKeys(fields, expected) {
  const actual = Object.keys(fields);
  if (actual.length !== expected.length) throw new LexError("BAD_ARG");
  if (expected.some((key) => !Object.prototype.hasOwnProperty.call(fields, key))) {
    throw new LexError("BAD_ARG");
  }
}

module.exports = { LexError, splitLine, parseInteger, parseId, requireKeys };
