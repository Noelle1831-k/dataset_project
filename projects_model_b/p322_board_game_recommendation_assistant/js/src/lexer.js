"use strict";

class LexError extends Error {
  constructor(code, key = null) {
    super(code);
    this.code = code;
    this.key = key;
  }
}

function integerText(raw) {
  const body = raw.startsWith("-") ? raw.slice(1) : raw;
  return body.length > 0 && body.length <= 12 && /^[0-9]+$/.test(body);
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const fields = text.split(/\s+/);
  const command = fields[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new LexError("SYNTAX");
  const args = {};
  for (const field of fields.slice(1)) {
    const offset = field.indexOf("=");
    if (offset < 0) throw new LexError("SYNTAX");
    const key = field.slice(0, offset).toLowerCase();
    const value = field.slice(offset + 1);
    if (!/^[a-z0-9_]+$/.test(key) || value.length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("DUP_KEY", key);
    args[key] = value;
  }
  return { command, args };
}

function ensureAllowed(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("UNKNOWN_KEY", key);
  }
}

function ensureRequired(args, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("MISSING", key);
  }
}

function decodeInt(args, key, required = false, fallback = 0) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("MISSING", key);
    return fallback;
  }
  if (!integerText(args[key])) throw new LexError("BAD_TYPE", key);
  return Number(args[key]);
}

module.exports = { LexError, parseLine, ensureAllowed, ensureRequired, decodeInt };
