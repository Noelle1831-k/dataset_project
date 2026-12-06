"use strict";

const KINDS = ["landmark", "museum", "festival", "event"];
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const COUNTRY_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  const parts = [];
  for (const token of stripped.split(" ")) {
    if (token.length > 0) {
      parts.push(token);
    }
  }
  return parts;
}

function parseInteger(token, low, high) {
  if (token === undefined || token.length === 0 || token.length > 12) {
    return null;
  }
  let text = token;
  if (text[0] === "+") {
    text = text.slice(1);
  }
  if (text.length === 0) {
    return null;
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function charsAllowed(token, allowed) {
  for (const ch of token) {
    if (allowed.indexOf(ch) < 0) {
      return false;
    }
  }
  return true;
}

function validId(token) {
  if (token === undefined || token.length < 1 || token.length > 16) {
    return false;
  }
  return charsAllowed(token, ID_CHARS);
}

function validCountry(token) {
  if (token === undefined || token.length < 1 || token.length > 12) {
    return false;
  }
  return charsAllowed(token, COUNTRY_CHARS);
}

function validKind(token) {
  return KINDS.indexOf(token) >= 0;
}

module.exports = {
  KINDS,
  tokenize,
  parseInteger,
  validId,
  validCountry,
  validKind,
};
