"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = "LexError";
    this.code = code || "SYNTAX";
  }
}

function validKey(key) {
  return key.length > 0 && key.length <= 12 && /^[A-Za-z_]+$/.test(key);
}

function parseLine(line) {
  const trimmed = line.trim();
  if (!trimmed) return null;
  const parts = trimmed.split(/\s+/);
  const command = parts[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=")) throw new LexError("SYNTAX");
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!validKey(key) || !value || Object.prototype.hasOwnProperty.call(fields, key)
        || Object.keys(fields).length >= 16) throw new LexError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function requireFields(fields, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("ARG");
  }
}

function intField(fields, key, low, high) {
  let raw = fields[key];
  if (typeof raw !== "string") throw new LexError("ARG");
  if (raw.startsWith("+")) raw = raw.slice(1);
  if (!/^[0-9]+$/.test(raw) || raw.length > 9) throw new LexError("ARG");
  const value = parseInt(raw, 10);
  if (value < low || value > high) throw new LexError("ARG");
  return value;
}

function textField(fields, key) {
  const value = fields[key];
  if (typeof value !== "string" || value.length === 0) throw new LexError("ARG");
  return value;
}

function rejectExtra(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
}

module.exports = { LexError, parseLine, requireFields, intField, textField, rejectExtra };
