"use strict";

const WORD_RE = /^[A-Za-z0-9_]+$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const INT_RE = /^[+-]?\d+$/;

function tokenize(line) {
  // Split one line on arbitrary runs of whitespace.
  return String(line).trim().split(/\s+/).filter((token) => token.length > 0);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      return { pairs: null, err: "SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!key || !value || !KEY_RE.test(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, err: "SYNTAX" };
    }
    pairs[key] = value;
  }
  return { pairs, err: null };
}

function parseIntStrict(text, low, high) {
  // Strict decimal decoder with inclusive bounds and no float coercion.
  if (typeof text !== "string" || !INT_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseWord(text, maxLen = 8) {
  if (typeof text !== "string" || text.length > maxLen || !WORD_RE.test(text)) {
    return null;
  }
  return text.toUpperCase();
}

function parseTeam(text) {
  if (typeof text !== "string") {
    return null;
  }
  const upper = text.toUpperCase();
  return upper === "RED" || upper === "BLUE" ? upper : null;
}

function requireKeys(pairs, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return "ARG";
    }
  }
  return null;
}

function rejectKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return "ARG";
    }
  }
  return null;
}

module.exports = {
  tokenize,
  parsePairs,
  parseIntStrict,
  parseWord,
  parseTeam,
  requireKeys,
  rejectKeys,
};
