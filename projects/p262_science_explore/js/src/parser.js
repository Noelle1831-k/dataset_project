"use strict";

const FIELDS = ["PHYS", "CHEM", "BIO"];

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function fieldIndex(text) {
  for (let i = 0; i < FIELDS.length; i += 1) {
    if (text === FIELDS[i]) {
      return i;
    }
  }
  return -1;
}

function fieldName(code) {
  return code >= 0 && code < FIELDS.length ? FIELDS[code] : "ALL";
}

function validId(text) {
  if (!text || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
      (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function parseBounded(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { FIELDS, splitLine, fieldIndex, fieldName, validId, parseBounded };
