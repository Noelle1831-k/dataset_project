"use strict";

const MAX_ID_LEN = 16;
const MAX_TITLE_LEN = 24;
const MAX_INT_TEXT = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const raw = trimmed.split(/\s+/);
  const out = [];
  for (const piece of raw) {
    if (piece.length > 0) {
      out.push(piece);
    }
  }
  return out;
}

function isValidId(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const letter = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
    const digit = ch >= "0" && ch <= "9";
    if (letter || digit || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function isValidTitle(text) {
  if (text.length < 1 || text.length > MAX_TITLE_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text, low, high) {
  if (text.length === 0 || text.length > MAX_INT_TEXT) {
    return null;
  }
  let index = 0;
  if (text[0] === "+" || text[0] === "-") {
    index = 1;
    if (index >= text.length) {
      return null;
    }
  }
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    index += 1;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function arity(tokens, expected) {
  return tokens.length - 1 === expected;
}

module.exports = { tokenize, isValidId, isValidTitle, parseIntStrict, arity };
