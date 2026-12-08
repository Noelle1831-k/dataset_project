"use strict";
// Line tokenizer and scalar decoders for the TaskOrganizer protocol.
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const INT_RE = /^[+-]?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code || "SYNTAX";
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || !parts[0]) throw new LexError("SYNTAX");
  const cmd = parts[0].toUpperCase();
  const args = {};
  for (const raw of parts.slice(1)) {
    if ((raw.match(/=/g) || []).length !== 1) throw new LexError("SYNTAX");
    const [key, value] = raw.split("=");
    if (!key || !value || Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
    args[key] = value;
  }
  return { cmd, args };
}

function asInt(value, lo, hi) {
  if (!INT_RE.test(value)) throw new LexError("SYNTAX");
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < lo || number > hi) throw new LexError("SYNTAX");
  return number;
}

function asId(value) {
  if (!ID_RE.test(value)) throw new LexError("SYNTAX");
  return value;
}

function ensureKeys(args, allowed, required = []) {
  const keys = Object.keys(args);
  if (keys.some((key) => !allowed.includes(key))) throw new LexError("SYNTAX");
  if (required.some((key) => !keys.includes(key))) throw new LexError("SYNTAX");
  return args;
}

module.exports = { LexError, tokenize, asInt, asId, ensureKeys };
