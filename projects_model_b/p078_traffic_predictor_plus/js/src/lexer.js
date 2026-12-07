"use strict";

const ID_PATTERN = /^[A-Za-z0-9_.:-]{1,32}$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function hasOwn(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    throw new ProtocolError("EMPTY");
  }
  return { command: parts[0], tokens: parts.slice(1) };
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pieces[0];
    const value = pieces[1];
    if (key === "" || value === "" || hasOwn(pairs, key)) {
      throw new ProtocolError("SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseIntArg(pairs, key, minimum, maximum, required = false, fallback = 0) {
  if (!hasOwn(pairs, key)) {
    if (required) {
      throw new ProtocolError("SYNTAX");
    }
    return fallback;
  }
  const text = pairs[key];
  if (!/^[0-9]+$/.test(text)) {
    throw new ProtocolError("BOUNDS");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    throw new ProtocolError("BOUNDS");
  }
  return value;
}

function parseIdArg(pairs, key, required = true, fallback = "") {
  if (!hasOwn(pairs, key)) {
    if (required) {
      throw new ProtocolError("SYNTAX");
    }
    return fallback;
  }
  const value = pairs[key];
  if (!ID_PATTERN.test(value)) {
    throw new ProtocolError("BOUNDS");
  }
  return value;
}

function parseStatus(pairs, fallback = null) {
  if (!hasOwn(pairs, "status")) {
    return fallback;
  }
  if (pairs.status === "open") {
    return 0;
  }
  if (pairs.status === "closed") {
    return 1;
  }
  throw new ProtocolError("BOUNDS");
}

function rejectExtra(pairs, allowed) {
  const permitted = new Set(allowed);
  for (const key of Object.keys(pairs)) {
    if (!permitted.has(key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

module.exports = {
  ProtocolError,
  tokenize,
  parsePairs,
  parseIntArg,
  parseIdArg,
  parseStatus,
  rejectExtra,
};
