"use strict";

const COMMANDS = new Set([
  "INIT", "PLACE", "REMOVE", "ROLLBACK", "LEADERBOARD", "INSPECT", "EXIT", "QUIT",
]);
const INTEGER = /^-?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseLine(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  const command = parts[0].toUpperCase();
  if (!COMMANDS.has(command)) {
    throw new LexError("CMD");
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equalAt = token.indexOf("=");
    if (equalAt < 1 || equalAt === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, equalAt);
    const value = token.slice(equalAt + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function allowOnly(fields, allowed) {
  const keys = Object.keys(fields);
  for (const key of keys) {
    if (!allowed.has(key)) {
      throw new LexError("ARG");
    }
  }
}

function has(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function decodeInt(fields, key, defaultValue) {
  if (!has(fields, key)) {
    if (defaultValue === undefined) {
      throw new LexError("ARG");
    }
    return defaultValue;
  }
  const raw = fields[key];
  if (!INTEGER.test(raw)) {
    throw new LexError("TYPE");
  }
  return Number(raw);
}

function requireKeys(fields, keys) {
  for (const key of keys) {
    if (!has(fields, key)) {
      throw new LexError("ARG");
    }
  }
}

function inRange(value, low, high) {
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
}

module.exports = {
  COMMANDS,
  LexError,
  tokenize,
  parseLine,
  allowOnly,
  has,
  decodeInt,
  requireKeys,
  inRange,
};
