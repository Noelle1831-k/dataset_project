"use strict";
// Token scanning and primitive validators for the receipt protocol.
const MAX_ID_LEN = 12;
const MAX_NAME_LEN = 24;
const MAX_CAT_LEN = 16;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isAlphaNum(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
    (ch >= "0" && ch <= "9") || ch === "_";
}

function parseId(tok) {
  if (tok === undefined || tok.length < 1 || tok.length > MAX_ID_LEN) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (!isAlphaNum(tok[i])) {
      return null;
    }
  }
  return tok;
}

function parseName(tok, limit) {
  const cap = limit === undefined ? MAX_NAME_LEN : limit;
  if (tok === undefined || tok.length < 1 || tok.length > cap) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 33 || code > 126) {
      return null;
    }
  }
  return tok;
}

function parseCategory(tok, allowStar) {
  if (allowStar && tok === "*") {
    return "*";
  }
  return parseName(tok, MAX_CAT_LEN);
}

function parseIntStrict(tok, low, high) {
  if (tok === undefined || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    start = 1;
  }
  if (start === tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(tok, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function daysInMonth(year, month) {
  if (month === 2) {
    const leap = (year % 4 === 0 && year % 100 !== 0) || year % 400 === 0;
    return leap ? 29 : 28;
  }
  if (month === 4 || month === 6 || month === 9 || month === 11) {
    return 30;
  }
  return 31;
}

function parseDate(tok) {
  if (tok === undefined || tok.length !== 8) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (tok[i] < "0" || tok[i] > "9") {
      return null;
    }
  }
  const year = parseInt(tok.slice(0, 4), 10);
  const month = parseInt(tok.slice(4, 6), 10);
  const day = parseInt(tok.slice(6, 8), 10);
  if (year < 1970 || year > 2100 || month < 1 || month > 12) {
    return null;
  }
  if (day < 1 || day > daysInMonth(year, month)) {
    return null;
  }
  return parseInt(tok, 10);
}

function parseAmount(tok, allowZero) {
  const low = allowZero ? 0 : 1;
  return parseIntStrict(tok, low, 100000000);
}

function formatDate(value) {
  return String(value).padStart(8, "0");
}

module.exports = {
  tokenize, parseId, parseName, parseCategory, parseIntStrict,
  parseDate, parseAmount, formatDate, daysInMonth,
};
