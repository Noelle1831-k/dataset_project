"use strict";

const ALLOWED = {
  REGISTER: new Set(["id", "title", "category", "level", "minutes", "rating", "format"]),
  UPDATE: new Set(["id", "title", "category", "level", "minutes", "rating", "format"]),
  REMOVE: new Set(["id"]),
  ROLLBACK: new Set(["steps"]),
  FILTER: new Set(["id", "category", "level", "max_minutes", "min_rating", "format"]),
  LEADERBOARD: new Set(["top", "category"]),
  REPORT: new Set(),
  EXIT: new Set(),
  QUIT: new Set(),
};
const NAME_PATTERN = /^[A-Za-z0-9_-]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function tokenizeLine(line) {
  const words = line.trim().split(/\s+/);
  if (words.length === 0 || words[0] === "") throw new ProtocolError("SYNTAX");
  const command = words[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(ALLOWED, command)) {
    throw new ProtocolError("SYNTAX");
  }
  const allowed = ALLOWED[command];
  const fields = Object.create(null);
  for (const word of words.slice(1)) {
    const split = word.indexOf("=");
    if (split < 1 || word.indexOf("=", split + 1) >= 0) throw new ProtocolError("SYNTAX");
    const key = word.slice(0, split);
    const value = word.slice(split + 1);
    if (value === "" || hasField(fields, key)) throw new ProtocolError("SYNTAX");
    if (!allowed.has(key)) throw new ProtocolError("ARG");
    fields[key] = value;
  }
  return { command, fields };
}

function parseInteger(fields, key, low, high, fallback, required) {
  if (!hasField(fields, key)) {
    if (required) throw new ProtocolError("ARG");
    return fallback;
  }
  const raw = fields[key];
  if (!/^[0-9]+$/.test(raw)) throw new ProtocolError("ARG");
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function parseName(fields, key, limit, required) {
  if (!hasField(fields, key)) {
    if (required) throw new ProtocolError("ARG");
    return undefined;
  }
  const raw = fields[key];
  if (raw.length < 1 || raw.length > limit || !NAME_PATTERN.test(raw)) {
    throw new ProtocolError("ARG");
  }
  return raw;
}

module.exports = { ProtocolError, hasField, tokenizeLine, parseInteger, parseName };
