"use strict";

const MAX_UINT = 1000000;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") throw new LexError("SYNTAX");
  const verb = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(verb)) throw new LexError("SYNTAX");
  const fields = {};
  for (const token of parts.slice(1)) {
    const at = token.indexOf("=");
    if (at < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!/^[a-z]+$/.test(key) || value.length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("ARG");
    fields[key] = value;
  }
  return { verb, fields };
}

function decodeUint(text, maximum = MAX_UINT) {
  if (!/^\d+$/.test(text)) throw new LexError("ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < 0 || value > maximum) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeId(text) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(text)) throw new LexError("ARG");
  return text;
}

function requireField(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("ARG");
  return fields[key];
}

function rejectExtra(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new LexError("ARG");
  }
}

module.exports = { LexError, tokenize, decodeUint, decodeId, requireField, rejectExtra };
