"use strict";

// Strict tokenizer and scalar decoders for the Speed Master protocol.
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitPairs(line) {
  // Decode a raw line into an upper-case command and its key/value map.
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    throw new ProtocolError("BAD_SYNTAX");
  }
  const tokens = trimmed.split(/\s+/);
  const command = tokens[0].toUpperCase();
  const pairs = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new ProtocolError("BAD_SYNTAX");
    }
    const key = token.slice(0, split).toLowerCase();
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("BAD_ARG");
    }
    pairs[key] = token.slice(split + 1);
  }
  return { command, pairs };
}

function parseIntStrict(raw) {
  // Decode a strict non-negative decimal integer, rejecting signs and junk.
  if (raw.length === 0) {
    throw new ProtocolError("BAD_TYPE");
  }
  for (let index = 0; index < raw.length; index += 1) {
    const code = raw.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new ProtocolError("BAD_TYPE");
    }
  }
  if (raw.length > 9) {
    throw new ProtocolError("RANGE");
  }
  return Number(raw);
}

function parseId(raw) {
  // Validate a short identifier used for cars and tracks.
  if (!ID_PATTERN.test(raw)) {
    throw new ProtocolError("BAD_ARG");
  }
  return raw;
}

function requireKeys(pairs, keys) {
  // Require the argument map to contain exactly the expected keys.
  const actual = Object.keys(pairs);
  if (actual.length !== keys.length) {
    throw new ProtocolError("BAD_ARG");
  }
  const values = [];
  for (let index = 0; index < keys.length; index += 1) {
    const key = keys[index];
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("BAD_ARG");
    }
    values.push(pairs[key]);
  }
  return values;
}

function bounded(value, low, high) {
  // Ensure an integer stays inside the inclusive numeric bounds.
  if (value < low || value > high) {
    throw new ProtocolError("RANGE");
  }
  return value;
}

module.exports = { ProtocolError, splitPairs, parseIntStrict, parseId, requireKeys, bounded };
