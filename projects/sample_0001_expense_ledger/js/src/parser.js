"use strict";

function tokenizeLine(rawLine) {
  const trimmed = rawLine.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parsePosInt(tok) {
  if (!/^[+]?\d+$/.test(tok)) {
    return null;
  }
  const val = parseInt(tok, 10);
  if (!Number.isSafeInteger(val) || val <= 0) {
    return null;
  }
  return val;
}

function validateArity(tokens, expected) {
  if (tokens.length !== expected) {
    return false;
  }
  return true;
}

function parseRangeBounds(tokLo, tokHi) {
  const lo = parsePosInt(tokLo);
  const hi = parsePosInt(tokHi);
  if (lo === null || hi === null) {
    return null;
  }
  if (lo > hi) {
    return null;
  }
  return { lo, hi };
}

module.exports = { tokenizeLine, parsePosInt, validateArity, parseRangeBounds };
