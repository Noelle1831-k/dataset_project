"use strict";

// Line tokenizer and strict integer argument validation helpers.

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const text = String(tok).trim();
  if (!text) {
    return null;
  }
  let i = 0;
  if (text[0] === "-") {
    i = 1;
  }
  if (i >= text.length) {
    return null;
  }
  while (i < text.length) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    i += 1;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parsePositive(tok) {
  const value = parseInteger(tok);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseNonNegative(tok) {
  const value = parseInteger(tok);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parseBounds(tok, low, high) {
  const value = parseInteger(tok);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function argCount(tokens, expected) {
  return tokens.length === expected;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function nameOk(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > 24) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_")) {
      return false;
    }
  }
  return true;
}

module.exports = {
  tokenize,
  parseInteger,
  parsePositive,
  parseNonNegative,
  parseBounds,
  argCount,
  clamp,
  nameOk,
};
