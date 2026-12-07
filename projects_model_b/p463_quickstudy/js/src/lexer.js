"use strict";

// Line tokenizer and strict scalar decoders for the QuickStudy protocol.

const MAX_UINT_DIGITS = 9;

function splitWords(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parsePairs(words) {
  const pairs = Object.create(null);
  for (const word of words) {
    const at = word.indexOf("=");
    if (at < 0) {
      return null;
    }
    const key = word.slice(0, at);
    const value = word.slice(at + 1);
    if (key.length === 0 || value.length === 0) {
      return null;
    }
    if (pairs[key] !== undefined) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function unknownKeys(pairs, allowed) {
  const extra = [];
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      extra.push(key);
    }
  }
  return extra;
}

function parseUint(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (text.length > MAX_UINT_DIGITS) {
    return null;
  }
  let total = 0;
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
  }
  return total;
}

function decodeUint(pairs, key, low, high) {
  if (pairs[key] === undefined) {
    return null;
  }
  const value = parseUint(pairs[key]);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { splitWords, parsePairs, unknownKeys, parseUint, decodeUint };
