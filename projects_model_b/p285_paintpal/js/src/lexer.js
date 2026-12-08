"use strict";

// Compact tokenizer and strict primitive decoders for the line protocol.

const MAX_TOKENS = 16;
const MAX_INT_DIGITS = 9;

function tokenize(line) {
  if (typeof line !== "string" || line.trim().length === 0) {
    return [];
  }
  return line.trim().split(/\s+/);
}

function isAsciiLetter(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function isAsciiDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isIdentifier(token, limit = 16) {
  if (!token || token.length > limit) {
    return false;
  }
  for (const ch of token) {
    if (!(isAsciiLetter(ch) || isAsciiDigit(ch) || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function decodeInt(token) {
  if (!token || token.length > MAX_INT_DIGITS) {
    return null;
  }
  if (token[0] === "-" || token[0] === "+") {
    return null;
  }
  for (const ch of token) {
    if (!isAsciiDigit(ch)) {
      return null;
    }
  }
  return parseInt(token, 10);
}

function decodeBounded(token, low, high) {
  const value = decodeInt(token);
  if (value === null || value < low || value > high) {
    return { value: null, error: "ERR BAD_VALUE" };
  }
  return { value, error: null };
}

function splitKeyValue(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) {
    return null;
  }
  return { key: token.slice(0, at), value: token.slice(at + 1) };
}

function decodeChoice(token, choices) {
  if (typeof token !== "string") {
    return { value: null, error: "ERR BAD_VALUE" };
  }
  if (!choices.includes(token)) {
    return { value: null, error: "ERR BAD_VALUE" };
  }
  return { value: token, error: null };
}

function idCompare(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  MAX_TOKENS,
  tokenize,
  isIdentifier,
  decodeInt,
  decodeBounded,
  splitKeyValue,
  decodeChoice,
  idCompare,
};
