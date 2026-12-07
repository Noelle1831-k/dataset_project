"use strict";

const DIGITS = "0123456789";
const TOKEN_EXTRA = "_-";
const MAX_DIGITS = 12;

function isDigit(ch) {
  return DIGITS.indexOf(ch) >= 0;
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  if (text.length - start > MAX_DIGITS) {
    return null;
  }
  let seen = 0;
  for (let i = start; i < text.length; i += 1) {
    if (!isDigit(text[i])) {
      return null;
    }
    seen += 1;
  }
  if (seen === 0) {
    return null;
  }
  return parseInt(text, 10);
}

function isToken(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isDigit(ch) || (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")) {
      continue;
    }
    if (TOKEN_EXTRA.indexOf(ch) >= 0) {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  if (typeof value !== "number" || !Number.isInteger(value)) {
    return false;
  }
  return value >= low && value <= high;
}

function tokenize(line) {
  const out = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r") {
      if (cur.length > 0) {
        out.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    out.push(cur);
  }
  return out;
}

function parseCommand(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return { cmd: "", args: [] };
  }
  return { cmd: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseFields(tokens, count) {
  if (tokens.length !== count) {
    return null;
  }
  const values = [];
  for (let i = 0; i < count; i += 1) {
    const num = parseIntStrict(tokens[i]);
    if (num === null) {
      return null;
    }
    values.push(num);
  }
  return values;
}

function lowerAscii(text) {
  let out = "";
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch >= "A" && ch <= "Z") {
      out += String.fromCharCode(ch.charCodeAt(0) + 32);
    } else {
      out += ch;
    }
  }
  return out;
}

module.exports = {
  isDigit,
  parseIntStrict,
  isToken,
  inRange,
  tokenize,
  parseCommand,
  parseFields,
  lowerAscii
};
