"use strict";

const CLASS_CODES = ["STD", "SUP", "DLX"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const body = String(text);
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(body);
  if (!Number.isSafeInteger(value) || value < 0) {
    return null;
  }
  return value;
}

function parseIntRange(text, low, high) {
  const value = parseUint(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseClass(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (CLASS_CODES.indexOf(text) >= 0) {
    return text;
  }
  return null;
}

function parseName(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const body = String(text);
  if (body.length < 1 || body.length > 24) {
    return null;
  }
  let ok = true;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body.charAt(i);
    const isDigit = ch >= "0" && ch <= "9";
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    if (isDigit || isLower || isUpper || ch === "_" || ch === "-") {
      continue;
    }
    ok = false;
  }
  if (!ok) {
    return null;
  }
  return body;
}

function expectTokens(tokens, count) {
  if (tokens === undefined || tokens === null) {
    return false;
  }
  return tokens.length === count;
}

function nextRoomId(rooms) {
  return "R" + String(rooms.length + 1);
}

function isDigits(text) {
  const value = parseUint(text);
  return value !== null;
}

module.exports = {
  CLASS_CODES,
  tokenize,
  parseUint,
  parseIntRange,
  parseClass,
  parseName,
  expectTokens,
  nextRoomId,
  isDigits,
};
