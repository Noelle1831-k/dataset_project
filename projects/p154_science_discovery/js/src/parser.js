"use strict";

const FIELD_MAX = 32;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const s = String(tok);
  if (s.length === 0) {
    return null;
  }
  let start = 0;
  let neg = false;
  if (s[0] === "+" || s[0] === "-") {
    neg = s[0] === "-";
    start = 1;
    if (s.length === 1) {
      return null;
    }
  }
  let val = 0;
  let digits = 0;
  for (let i = start; i < s.length; i += 1) {
    const code = s.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    val = val * 10 + (code - 48);
    digits += 1;
    if (digits > 12) {
      return null;
    }
  }
  if (digits === 0) {
    return null;
  }
  return neg ? -val : val;
}

function parsePositive(tok) {
  const v = parseInteger(tok);
  if (v === null || v <= 0) {
    return null;
  }
  return v;
}

function parseNonNegative(tok) {
  const v = parseInteger(tok);
  if (v === null || v < 0) {
    return null;
  }
  return v;
}

function validField(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > FIELD_MAX) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower && tok[i] !== "_" && tok[i] !== "-") {
      return false;
    }
  }
  return true;
}

const STATE_CODES = { OPEN: 0, LOCKED: 1, ARCHIVED: 2 };

function parseState(tok) {
  if (tok === "OPEN") {
    return 0;
  }
  if (tok === "LOCKED") {
    return 1;
  }
  if (tok === "ARCHIVED") {
    return 2;
  }
  return null;
}

module.exports = {
  FIELD_MAX,
  STATE_CODES,
  tokenize,
  parseInteger,
  parsePositive,
  parseNonNegative,
  validField,
  parseState,
};
