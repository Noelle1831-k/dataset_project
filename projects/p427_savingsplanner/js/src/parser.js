"use strict";

const MAX_TOKEN = 32;
const INT_LIMIT = 9000000000000000;

function tokenize(line) {
  const trimmed = line.replace(/^[ \t\r\n]+/, "").replace(/[ \t\r\n]+$/, "");
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/[ \t\r\n]+/);
}

function parseInteger(text) {
  if (text === undefined || text === null) {
    return { ok: false, value: 0 };
  }
  if (text.length === 0 || text.length > 18) {
    return { ok: false, value: 0 };
  }
  let pos = 0;
  let neg = false;
  if (text[0] === "+") {
    pos = 1;
  } else if (text[0] === "-") {
    neg = true;
    pos = 1;
  }
  if (pos >= text.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  while (pos < text.length) {
    const ch = text[pos];
    const digit = ch.charCodeAt(0) - 48;
    if (digit < 0 || digit > 9) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + digit;
    pos += 1;
  }
  if (neg) {
    value = -value;
  }
  if (value > INT_LIMIT || value < -INT_LIMIT) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: value };
}

function validId(text) {
  if (text.length < 1 || text.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (isDigit || isUpper || isLower || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validName(text) {
  if (text.length < 1 || text.length > MAX_TOKEN) {
    return false;
  }
  return !/[ \t\r\n]/.test(text);
}

function parsePositive(text) {
  const parsed = parseInteger(text);
  if (!parsed.ok || parsed.value <= 0) {
    return { ok: false, value: 0 };
  }
  return parsed;
}

module.exports = {
  MAX_TOKEN,
  INT_LIMIT,
  tokenize,
  parseInteger,
  validId,
  validName,
  parsePositive,
};
