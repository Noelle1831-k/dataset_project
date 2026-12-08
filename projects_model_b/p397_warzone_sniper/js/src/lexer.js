"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) {
    return null;
  }
  const chunks = text.split(/\s+/);
  if (chunks.length > 9) {
    throw new LexError("BAD_SYNTAX");
  }
  const command = chunks[0].toUpperCase();
  if (!/^[A-Z0-9]{1,15}$/.test(command)) {
    throw new LexError("BAD_SYNTAX");
  }
  const args = {};
  for (const chunk of chunks.slice(1)) {
    const pieces = chunk.split("=");
    if (pieces.length !== 2) {
      throw new LexError("BAD_SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!key || !value || key.length > 12 || value.length > 64) {
      throw new LexError("BAD_SYNTAX");
    }
    if (!/^[a-z_]+$/.test(key)) {
      throw new LexError("BAD_SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("BAD_SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function parseInteger(text) {
  if (!text || text.length > 18 || !/^-?[0-9]+$/.test(text)) {
    throw new LexError("BAD_VALUE");
  }
  return Number(text);
}

function requireInt(line, key, low, high) {
  if (!(key in line.args)) {
    throw new LexError("BAD_ARG");
  }
  const value = parseInteger(line.args[key]);
  if (value < low || value > high) {
    throw new LexError("BAD_VALUE");
  }
  return value;
}

function optionalInt(line, key, low, high, fallback) {
  if (!(key in line.args)) {
    return fallback;
  }
  const value = parseInteger(line.args[key]);
  if (value < low || value > high) {
    throw new LexError("BAD_VALUE");
  }
  return value;
}

function requireText(line, key, limit = 64) {
  const value = line.args[key];
  if (value === undefined || !value || value.length > limit) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function optionalText(line, key, fallback, limit = 64) {
  const value = line.args[key];
  if (value === undefined) {
    return fallback;
  }
  if (!value || value.length > limit) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function ensureKeys(line, allowed) {
  for (const key of Object.keys(line.args)) {
    if (!allowed.includes(key)) {
      throw new LexError("BAD_ARG");
    }
  }
}

function requireNoArgs(line) {
  if (Object.keys(line.args).length > 0) {
    throw new LexError("BAD_ARG");
  }
}

module.exports = {
  LexError,
  parseLine,
  parseInteger,
  requireInt,
  optionalInt,
  requireText,
  optionalText,
  ensureKeys,
  requireNoArgs,
};
