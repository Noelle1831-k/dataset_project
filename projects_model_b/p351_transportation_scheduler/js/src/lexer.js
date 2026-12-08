"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenizeLine(line) {
  return line.trim().split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2) {
      throw new ProtocolError("ERR SYNTAX");
    }
    const [key, value] = parts;
    if (!key || !value || pairs[key] !== undefined) {
      throw new ProtocolError("ERR SYNTAX");
    }
    if (!/^[A-Za-z0-9_]+$/.test(key)) {
      throw new ProtocolError("ERR SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  return value;
}

function parseToken(text, limit = 32) {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  return text;
}

function requireExact(pairs, keys) {
  if (keys.some((key) => pairs[key] === undefined)) {
    throw new ProtocolError("ERR BAD_ARG");
  }
  if (Object.keys(pairs).some((key) => !keys.includes(key))) {
    throw new ProtocolError("ERR BAD_FIELD");
  }
}

function optionalKeys(pairs, keys) {
  if (Object.keys(pairs).some((key) => !keys.includes(key))) {
    throw new ProtocolError("ERR BAD_FIELD");
  }
}

module.exports = {
  ProtocolError, tokenizeLine, parsePairs, parseIntStrict,
  parseToken, requireExact, optionalKeys,
};
