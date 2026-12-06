"use strict";

// Token and scalar validation helpers shared by the JavaScript engine.

const MAX_ID = 1000000000;
const MAX_SCORE = 100;
const NAME_LIMIT = 20;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value > MAX_ID) {
    return null;
  }
  return value;
}

function parseId(token) {
  const value = parseUint(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function validName(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > NAME_LIMIT) {
    return false;
  }
  for (const ch of token) {
    const code = ch.codePointAt(0);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function scoreInRange(value) {
  return value >= 0 && value <= MAX_SCORE;
}

module.exports = {
  MAX_ID,
  MAX_SCORE,
  NAME_LIMIT,
  tokenize,
  parseUint,
  parseId,
  validName,
  scoreInRange,
};
