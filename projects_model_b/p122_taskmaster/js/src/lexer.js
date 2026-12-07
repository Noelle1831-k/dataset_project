"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseUint(raw, low, high) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw) || raw.length > 14) {
    throw new LexError("SYNTAX");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function cleanWord(raw, limit) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > limit) {
    throw new LexError("ARG");
  }
  for (const ch of raw) {
    if (!/^[A-Za-z0-9_.-]$/.test(ch)) {
      throw new LexError("ARG");
    }
  }
  return raw;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw new LexError("SYNTAX");
  }
  const verb = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, split);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
    args[key] = token.slice(split + 1);
  }
  return { verb, args };
}

function requireKeys(args, allowed, needed = 0) {
  const keys = Object.keys(args);
  for (const key of keys) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
  if (keys.length < needed) {
    throw new LexError("ARG");
  }
  return args;
}

module.exports = { LexError, parseUint, cleanWord, tokenize, requireKeys };
