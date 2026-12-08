"use strict";

const MAX_TOKENS = 12;
const MAX_TOKEN_LENGTH = 32;
const DIGITS = "0123456789";

function uppercase(text) {
  return String(text).toUpperCase();
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    return null;
  }
  for (const part of parts) {
    if (part.length > MAX_TOKEN_LENGTH) {
      return null;
    }
  }
  return parts;
}

function parseInteger(text, low, high) {
  if (!text) {
    return null;
  }
  for (const char of text) {
    if (!DIGITS.includes(char)) {
      return null;
    }
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  if (!text || text.length > 16) {
    return null;
  }
  for (const char of text) {
    const upper = char.toUpperCase();
    const valid =
      DIGITS.includes(char) || char === "_" || (upper >= "A" && upper <= "Z");
    if (!valid) {
      return null;
    }
  }
  return text.toUpperCase();
}

function parseChoice(text, allowed) {
  const value = uppercase(text);
  return allowed.includes(value) ? value : null;
}

module.exports = {
  uppercase,
  tokenize,
  parseInteger,
  parseId,
  parseChoice,
};
