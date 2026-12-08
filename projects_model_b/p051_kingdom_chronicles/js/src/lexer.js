"use strict";

/** Protocol error carrying a stable machine-readable code. */
class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const ID_RE = /^[A-Za-z0-9_]{1,15}$/;
const HOUSE_RE = /^[A-Za-z0-9_]{1,12}$/;

function splitLine(line) {
  const text = String(line).trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/[ \t]+/).filter((part) => part.length > 0);
}

function isCommandWord(token) {
  return /^[A-Za-z]+$/.test(token);
}

function splitPairs(tokens) {
  const pairs = [];
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
      throw new LexError("SYNTAX");
    }
    pairs.push({ key: pieces[0], value: pieces[1] });
  }
  return pairs;
}

function hasKey(mapping, key) {
  return Object.prototype.hasOwnProperty.call(mapping, key);
}

function pairMap(pairs) {
  const mapping = {};
  for (const pair of pairs) {
    if (hasKey(mapping, pair.key)) {
      throw new LexError("SYNTAX");
    }
    mapping[pair.key] = pair.value;
  }
  return mapping;
}

function requireKeys(mapping, required, allowed) {
  for (const key of Object.keys(mapping)) {
    if (!allowed.includes(key)) {
      throw new LexError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!hasKey(mapping, key)) {
      throw new LexError("ARG");
    }
  }
}

function decodeInt(text, low, high, code) {
  const failCode = code === undefined ? "RANGE" : code;
  const body = text[0] === "-" || text[0] === "+" ? text.slice(1) : text;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    throw new LexError("SYNTAX");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError(failCode);
  }
  return value;
}

function decodeId(text) {
  if (!ID_RE.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text.toLowerCase();
}

function decodeHouse(text) {
  if (!HOUSE_RE.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text;
}

function decodeAsset(text) {
  if (!ID_RE.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text.toLowerCase();
}

module.exports = {
  LexError,
  splitLine,
  isCommandWord,
  splitPairs,
  pairMap,
  requireKeys,
  decodeInt,
  decodeId,
  decodeHouse,
  decodeAsset,
};
