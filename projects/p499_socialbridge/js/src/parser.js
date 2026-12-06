"use strict";

const VALID_ROLES = ["student", "grad", "pro"];

function isIdent(tok) {
  if (typeof tok !== "string" || tok.length < 1 || tok.length > 16) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!(alpha || (ch >= "0" && ch <= "9") || ch === "_")) {
      return false;
    }
  }
  return true;
}

function isField(tok) {
  if (typeof tok !== "string" || tok.length < 1 || tok.length > 12) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (tok[i] < "a" || tok[i] > "z") {
      return false;
    }
  }
  return true;
}

function isRole(tok) {
  return VALID_ROLES.includes(tok);
}

function parseIntStrict(tok) {
  if (typeof tok !== "string" || tok.length === 0 || tok.length > 8) {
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
    if (tok[i] < "0" || tok[i] > "9") {
      return null;
    }
  }
  return Number(tok);
}

function inRange(tok, low, high) {
  const value = parseIntStrict(tok);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function normalizeText(words) {
  if (words.length === 0) {
    return null;
  }
  const raw = words.join(" ");
  if (raw.length > 60) {
    return null;
  }
  for (let i = 0; i < raw.length; i += 1) {
    const ch = raw[i];
    if (ch === " ") {
      continue;
    }
    const code = ch.charCodeAt(0);
    if (code < 33 || code > 126 || ch === '"' || ch === "\\") {
      return null;
    }
  }
  return raw;
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function compareIdent(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  VALID_ROLES,
  isIdent,
  isField,
  isRole,
  parseIntStrict,
  inRange,
  normalizeText,
  splitLine,
  compareIdent,
};
