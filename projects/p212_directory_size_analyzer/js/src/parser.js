"use strict";

const MAX_BYTES = 1000000000000;
const MAX_DIRS = 512;
const MAX_HISTORY = 64;
const MAX_DEPTH = 32;
const MAX_NAME = 32;
const MAX_OWNER = 24;
const MAX_ID = 1000000000;

const WORD_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

function tokenize(line) {
  const raw = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i].length > 0) {
      tokens.push(raw[i]);
    }
  }
  return tokens;
}

function isCanonicalUint(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  if (text.length > 1 && text[0] === "0") {
    return false;
  }
  return true;
}

function parseUint(text, limit) {
  if (!isCanonicalUint(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isFinite(value) || value > limit) {
    return null;
  }
  return value;
}

function parseId(text) {
  const value = parseUint(text, MAX_ID);
  if (value === null || value < 1) {
    return null;
  }
  return value;
}

function validWord(text, limit) {
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  let index = 0;
  while (index < text.length) {
    if (WORD_CHARS.indexOf(text[index]) < 0) {
      return false;
    }
    index += 1;
  }
  return true;
}

function parseOwner(text) {
  if (!validWord(text, MAX_OWNER)) {
    return null;
  }
  return text;
}

function parseBounds(lowText, highText) {
  const low = parseUint(lowText, MAX_BYTES);
  const high = parseUint(highText, MAX_BYTES);
  if (low === null || high === null) {
    return null;
  }
  if (low > high) {
    return null;
  }
  return { low, high };
}

module.exports = {
  MAX_BYTES,
  MAX_DIRS,
  MAX_HISTORY,
  MAX_DEPTH,
  MAX_NAME,
  MAX_OWNER,
  MAX_ID,
  tokenize,
  isCanonicalUint,
  parseUint,
  parseId,
  validWord,
  parseOwner,
  parseBounds,
};
