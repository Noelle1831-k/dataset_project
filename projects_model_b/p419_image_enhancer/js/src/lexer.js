"use strict";

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntToken(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (!text || text.length > 16) {
    return false;
  }
  for (const char of text) {
    const ok = (char >= "a" && char <= "z")
      || (char >= "A" && char <= "Z")
      || (char >= "0" && char <= "9")
      || char === "_" || char === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function lowerWord(text) {
  return text ? text.toLowerCase() : null;
}

module.exports = { splitTokens, parseIntToken, validId, lowerWord };
