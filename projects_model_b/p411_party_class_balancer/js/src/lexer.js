"use strict";

// Tokenization and numeric validation shared by every JavaScript command.
const ID_PATTERN = /^[A-Za-z0-9_-]{1,12}$/;
const DIGIT_PATTERN = /^\d$/;

function splitLine(raw) {
  const text = raw.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function validId(token) {
  return typeof token === "string" && ID_PATTERN.test(token);
}

function decodeInt(token, low, high) {
  if (typeof token !== "string" || token.length === 0 || token.length > 11) {
    return undefined;
  }
  let body = token;
  let negative = false;
  if (token[0] === "-") {
    negative = true;
    body = token.slice(1);
  } else if (token[0] === "+") {
    return undefined;
  }
  if (body.length === 0 || body.length > 10) {
    return undefined;
  }
  for (const char of body) {
    if (!DIGIT_PATTERN.test(char)) {
      return undefined;
    }
  }
  let value = parseInt(body, 10);
  if (negative) {
    value = -value;
  }
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function tokenCount(tokens, expected) {
  return tokens.length === expected;
}

module.exports = { splitLine, validId, decodeInt, commandOf, tokenCount };
