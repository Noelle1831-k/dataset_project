"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(raw) {
  const text = raw.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  if (parts.length > 9) {
    throw new LexError("SYNTAX");
  }
  return parts;
}

function decodeInt(text, low, high) {
  if (!text || text.length > 12 || !/^[+-]?[0-9]+$/.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number.parseInt(text, 10);
  if (low !== undefined && value < low) {
    throw new LexError("RANGE");
  }
  if (high !== undefined && value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseArgs(parts, allowed) {
  const args = {};
  for (const token of parts) {
    const first = token.indexOf("=");
    if (first < 0 || first !== token.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, first);
    const value = token.slice(first + 1);
    if (!key || !value || key !== key.toLowerCase() || !allowed.includes(key)) {
      throw new LexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
    args[key] = value;
  }
  return args;
}

function parseLine(raw) {
  const parts = tokenize(raw);
  if (parts === null) {
    return null;
  }
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(parts[0])) {
    throw new LexError("SYNTAX");
  }
  return { command, parts: parts.slice(1) };
}

module.exports = { LexError, tokenize, decodeInt, parseArgs, parseLine };
