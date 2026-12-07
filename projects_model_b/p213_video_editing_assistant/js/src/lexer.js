"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return null;
  const command = parts[0].toUpperCase();
  const pairs = {};
  for (const token of parts.slice(1)) {
    if (!token.includes("=")) throw new LexError("ARG");
    const splitAt = token.indexOf("=");
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("ARG");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function parseIntField(pairs, key, required = true, fallback = 0) {
  const raw = pairs[key];
  if (raw === undefined) {
    if (required) throw new LexError("ARG");
    return fallback;
  }
  const body = raw.startsWith("+") ? raw.slice(1) : raw;
  if (!/^[0-9]+$/.test(body)) throw new LexError("ARG");
  const value = parseInt(body, 10);
  if (!Number.isSafeInteger(value) || value > 1000000000) throw new LexError("RANGE");
  return value;
}

function parseId(pairs) {
  const raw = pairs.id;
  if (raw === undefined || raw.length > 24 || !/^[A-Za-z0-9_-]+$/.test(raw)) {
    throw new LexError("ARG");
  }
  return raw;
}

function parseEnum(pairs, key, allowed, required = true, fallback = undefined) {
  const raw = pairs[key];
  if (raw === undefined) {
    if (required) throw new LexError("ARG");
    return fallback;
  }
  const value = raw.toLowerCase();
  if (!allowed.includes(value)) throw new LexError("ARG");
  return value;
}

function requireRange(value, low, high) {
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function rejectKeys(pairs, allowed) {
  if (Object.keys(pairs).some((key) => !allowed.includes(key))) throw new LexError("ARG");
}

module.exports = { LexError, splitLine, parseIntField, parseId,
  parseEnum, requireRange, rejectKeys };
