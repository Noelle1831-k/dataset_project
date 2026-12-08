"use strict";

const COMMANDS = ["DEFINE", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "RANK", "REPORT", "EXIT", "QUIT"];
const KINDS = ["unit", "integration", "edge", "stress"];
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const KEY_RE = /^[a-z_]{1,12}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return null;
  const command = parts[0];
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=")) throw new LexError("SYNTAX");
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!KEY_RE.test(key) || value.length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !/^\d{1,12}$/.test(raw)) throw new LexError("ARG");
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new LexError("ARG");
  return value;
}

function parseId(raw) {
  if (typeof raw !== "string" || !ID_RE.test(raw)) throw new LexError("ARG");
  return raw;
}

function requireFields(fields, required) {
  const keys = Object.keys(fields);
  if (keys.length !== required.length) throw new LexError("SYNTAX");
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("SYNTAX");
  }
  return fields;
}

function requireSubset(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
  return fields;
}

function pick(fields, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) throw new LexError("SYNTAX");
    return fallback;
  }
  return fields[key];
}

module.exports = { COMMANDS, KINDS, LexError, tokenize, parseInteger, parseId, requireFields, requireSubset, pick };
