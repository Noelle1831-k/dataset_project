"use strict";

const NAME_RE = /^[A-Za-z0-9_.:-]{1,24}$/;
const MAX_INT = 1000000000;
const MAX_QUANTITY = 5000000;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function decodeName(text) {
  if (typeof text !== "string" || !NAME_RE.test(text)) {
    throw new ProtocolError("BAD_NAME");
  }
  return text;
}

function decodeInt(text) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    throw new ProtocolError("BAD_INT");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_INT) {
    throw new ProtocolError("BAD_INT");
  }
  return value;
}

function decodeQuantity(text) {
  const value = decodeInt(text);
  if (Math.abs(value) > MAX_QUANTITY) {
    throw new ProtocolError("BAD_INT");
  }
  return value;
}

function parsePairs(tokens, allowed) {
  const keys = new Set(allowed);
  const pairs = Object.create(null);
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
      throw new ProtocolError("BAD_SYNTAX");
    }
    const [key, value] = pieces;
    if (!keys.has(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("BAD_SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

function requireKeys(pairs, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("BAD_SYNTAX");
    }
  }
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) {
      throw new ProtocolError("BAD_SYNTAX");
    }
  }
}

module.exports = {
  ProtocolError, MAX_INT, MAX_QUANTITY, tokenize, decodeName,
  decodeInt, decodeQuantity, parsePairs, requireKeys,
};
