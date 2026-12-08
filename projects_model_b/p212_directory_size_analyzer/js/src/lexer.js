"use strict";

const ID_MAX = 32;
const PATH_MAX = 96;
const TIER_MAX = 16;
const BYTES_MAX = 2000000000000;
const FILES_MAX = 100000000;
const DEPTH_MAX = 64;
const LIMIT_MAX = 50;

class ParseError extends Error {
  constructor(code, detail) {
    super(detail);
    this.code = code;
    this.detail = detail;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw new ParseError("SYNTAX", "blank command");
  }
  return { cmd: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      throw new ParseError("SYNTAX", "expected key=value");
    }
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (!allowed.includes(key)) {
      throw new ParseError("SYNTAX", "unknown key " + key);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ParseError("DUP_KEY", "repeated key " + key);
    }
    pairs[key] = raw;
  }
  return pairs;
}

function toInt(raw, name, low, high) {
  if (!/^[+-]?[0-9]+$/.test(raw)) {
    throw new ParseError("BAD_ARG", name + " must be an integer");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("RANGE", name + " out of range");
  }
  return value;
}

function toId(raw) {
  if (!/^[A-Za-z0-9_-]{1,32}$/.test(raw) || raw.length > ID_MAX) {
    throw new ParseError("BAD_ARG", "id value");
  }
  return raw;
}

function toPath(raw) {
  if (raw.length < 1 || raw.length > PATH_MAX || raw[0] !== "/" || !/^[\x21-\x7e]+$/.test(raw)) {
    throw new ParseError("BAD_ARG", "path value");
  }
  return raw;
}

function toTier(raw) {
  if (!/^[a-z0-9_-]{1,16}$/.test(raw) || raw.length > TIER_MAX) {
    throw new ParseError("BAD_ARG", "tier value");
  }
  return raw;
}

function toStatus(raw) {
  if (raw !== "active" && raw !== "archived") {
    throw new ParseError("BAD_ARG", "status value");
  }
  return raw;
}

function toChoice(raw, name, choices) {
  if (!choices.includes(raw)) {
    throw new ParseError("BAD_ARG", name + " value");
  }
  return raw;
}

module.exports = {
  BYTES_MAX, DEPTH_MAX, FILES_MAX, LIMIT_MAX,
  ParseError, parsePairs, toChoice, toId, toInt, toPath, toStatus, toTier, tokenize,
};
