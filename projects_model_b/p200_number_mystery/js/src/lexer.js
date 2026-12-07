"use strict";

const MAX_LINE = 1024;
const MAX_TOKENS = 9;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(text) {
  if (text.length > MAX_LINE) {
    throw new LexError("SYNTAX");
  }
  const parts = text.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) {
    return null;
  }
  if (parts.length > MAX_TOKENS || parts[0].includes("=") || !/^[A-Za-z]+$/.test(parts[0])) {
    throw new LexError("SYNTAX");
  }
  const params = {};
  for (const item of parts.slice(1)) {
    if (!item.includes("=")) {
      throw new LexError("SYNTAX");
    }
    const splitAt = item.indexOf("=");
    const key = item.slice(0, splitAt);
    const value = item.slice(splitAt + 1);
    if (!key || !value || value.includes("=") || !/^[A-Za-z]+$/.test(key)) {
      throw new LexError("SYNTAX");
    }
    const lower = key.toLowerCase();
    if (Object.prototype.hasOwnProperty.call(params, lower)) {
      throw new LexError("SYNTAX");
    }
    params[lower] = value;
  }
  return { command: parts[0].toLowerCase(), params };
}

function decodeInt(text, low, high) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    throw new LexError("SYNTAX");
  }
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (body.length > 18) {
    throw new LexError("BOUNDS");
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < low || value > high) {
    throw new LexError("BOUNDS");
  }
  return value;
}

function requireParams(params, allowed, required) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) {
      throw new LexError("ARG");
    }
  }
}

function textParam(params, key, choices, fallback) {
  const raw = Object.prototype.hasOwnProperty.call(params, key) ? params[key] : fallback;
  if (raw === undefined) {
    throw new LexError("ARG");
  }
  const value = raw.toLowerCase();
  if (!choices.includes(value)) {
    throw new LexError("ARG");
  }
  return value;
}

function optionalInt(params, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(params, key)) {
    return fallback;
  }
  return decodeInt(params[key], low, high);
}

module.exports = { LexError, parseLine, decodeInt, requireParams, textParam, optionalInt };
