"use strict";

const MAX_KEY_LEN = 16;
const MAX_VALUE_LEN = 24;
const MAX_INT_DIGITS = 9;
const NAME_RE = /^[A-Za-z0-9_-]+$/;
const KEY_RE = /^[a-z][a-z_]*$/;
const INT_RE = /^[+-]?[0-9]+$/;

function protocolError(code) {
  const failure = new Error(code);
  failure.code = code;
  return failure;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return null;
  }
  return trimmed.split(/[ \t]+/);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const head = token.indexOf("=");
    if (head < 1 || head !== token.lastIndexOf("=")) {
      throw protocolError("SYNTAX");
    }
    const key = token.slice(0, head);
    const raw = token.slice(head + 1);
    if (key.length > MAX_KEY_LEN || !KEY_RE.test(key)) {
      throw protocolError("SYNTAX");
    }
    if (raw.length === 0 || raw.length > MAX_VALUE_LEN || !NAME_RE.test(raw)) {
      throw protocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw protocolError("BAD_ARG");
    }
    pairs[key] = raw;
  }
  return pairs;
}

function decodeInt(raw, low, high) {
  if (!INT_RE.test(raw)) {
    throw protocolError("BAD_ARG");
  }
  let body = raw;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length > MAX_INT_DIGITS) {
    throw protocolError("BAD_ARG");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw protocolError("BAD_ARG");
  }
  return value;
}

function decodeId(raw) {
  if (raw.length === 0 || raw.length > MAX_VALUE_LEN || !NAME_RE.test(raw)) {
    throw protocolError("BAD_ARG");
  }
  return raw;
}

function decodeEnum(raw, allowed) {
  if (allowed.indexOf(raw) < 0) {
    throw protocolError("BAD_ARG");
  }
  return raw;
}

function hasKey(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function requireKeys(pairs, required) {
  for (const key of required) {
    if (!hasKey(pairs, key)) {
      throw protocolError("SYNTAX");
    }
  }
  return pairs;
}

module.exports = {
  MAX_KEY_LEN,
  MAX_VALUE_LEN,
  hasKey,
  protocolError,
  tokenize,
  parsePairs,
  decodeInt,
  decodeId,
  decodeEnum,
  requireKeys,
};
