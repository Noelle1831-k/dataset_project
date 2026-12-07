"use strict";

// Tokenizer and primitive validators shared by every command module.

const DIGITS = "0123456789";
const ID_EXTRA = "_-";
const INT_LIMIT = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "-") {
    negative = true;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > INT_LIMIT) {
    return null;
  }
  for (const ch of body) {
    if (!DIGITS.includes(ch)) {
      return null;
    }
  }
  let value = 0;
  for (const ch of body) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return negative ? -value : value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function asciiAlnum(ch) {
  if (DIGITS.includes(ch)) {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  return ch >= "A" && ch <= "Z";
}

function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 31) {
    return false;
  }
  for (const ch of text) {
    if (asciiAlnum(ch) || ID_EXTRA.includes(ch)) {
      continue;
    }
    return false;
  }
  return true;
}

function oneOf(text, allowed) {
  if (typeof text !== "string") {
    return false;
  }
  return allowed.indexOf(text) >= 0;
}

module.exports = { tokenize, parseInteger, inRange, validId, oneOf };
