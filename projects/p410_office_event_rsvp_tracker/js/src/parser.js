"use strict";

const STATUS_VALUES = ["YES", "NO", "MAYBE", "PENDING"];
const DIGIT_LIMIT = 1000000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isNameToken(text, limit) {
  if (text.length === 0 || text.length > limit) {
    return false;
  }
  let count = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (digit || upper || lower || code === 95) {
      count += 1;
    } else {
      return false;
    }
  }
  return count > 0;
}

function parseInteger(text, low, high) {
  if (text.length === 0 || text.length > 14) {
    return null;
  }
  let start = 0;
  let negative = false;
  if (text.charAt(0) === "-") {
    negative = true;
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
    if (value > DIGIT_LIMIT) {
      return null;
    }
  }
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseStatus(text, allowPending) {
  for (let i = 0; i < STATUS_VALUES.length; i += 1) {
    if (STATUS_VALUES[i] === text) {
      if (text === "PENDING" && !allowPending) {
        return null;
      }
      return text;
    }
  }
  return null;
}

function exactArity(parts, expected) {
  return parts.length === expected;
}

module.exports = {
  STATUS_VALUES,
  tokenize,
  isNameToken,
  parseInteger,
  parseStatus,
  exactArity,
};
