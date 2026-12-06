"use strict";

const MAX_TOKEN = 24;

function splitLine(line) {
  const tokens = [];
  const parts = line.trim().split(/\s+/);
  for (const part of parts) {
    const trimmed = part.trim();
    if (trimmed) {
      tokens.push(trimmed);
    }
  }
  return tokens;
}

function isDigitText(text) {
  if (!text) {
    return false;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return false;
  }
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, low, high) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length > MAX_TOKEN || !isDigitText(token)) {
    return null;
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parsePid(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length < 2 || token.length > MAX_TOKEN) {
    return null;
  }
  if (token[0] !== "P") {
    return null;
  }
  const body = token.slice(1);
  if (!/^[0-9]+$/.test(body)) {
    return null;
  }
  if (body.length > 1 && body[0] === "0") {
    return null;
  }
  return token;
}

function upperToken(token) {
  if (token === undefined || token === null) {
    return "";
  }
  return String(token).toUpperCase();
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  MAX_TOKEN,
  splitLine,
  isDigitText,
  parseIntStrict,
  parsePid,
  upperToken,
  arity,
};
