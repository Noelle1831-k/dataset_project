"use strict";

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

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

module.exports = { parsePosInt, tokenize };
