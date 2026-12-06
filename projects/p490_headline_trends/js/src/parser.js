"use strict";
// Line tokenizer and strict scalar validators shared by every command.

const MAX_ABS_INT = 1000000000;
const ID_RE = /^[A-Za-z0-9_]+$/;
const CAT_RE = /^[a-z-]+$/;

function splitTokens(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function isDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (text.length === 0 || text.length > 12) {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "-") {
    negative = true;
    body = body.slice(1);
    if (body.length === 0) {
      return null;
    }
  }
  if (!isDigits(body)) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
    if (value > MAX_ABS_INT) {
      return null;
    }
  }
  return negative ? -value : value;
}

function isValidId(text) {
  if (text.length === 0 || text.length > 16) {
    return false;
  }
  return ID_RE.test(text);
}

function isValidCategory(text) {
  if (text.length === 0 || text.length > 12) {
    return false;
  }
  return CAT_RE.test(text);
}

function divTrunc(value, denom) {
  if (value >= 0) {
    return Math.floor(value / denom);
  }
  return -Math.floor(-value / denom);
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

module.exports = {
  splitTokens,
  parseInteger,
  isValidId,
  isValidCategory,
  divTrunc,
  clamp
};
