"use strict";

// Lexical decoding for a single whitespace-delimited protocol line.

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(text, low, high) {
  if (text.length === 0) {
    return { value: 0, code: "SYNTAX" };
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return { value: 0, code: "SYNTAX" };
    }
  }
  let value = 0;
  for (const ch of text) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > high) {
      return { value: 0, code: "RANGE" };
    }
  }
  if (value < low) {
    return { value: 0, code: "RANGE" };
  }
  return { value, code: null };
}

function parsePair(token) {
  const split = token.indexOf("=");
  if (split <= 0 || split === token.length - 1) {
    return null;
  }
  const key = token.slice(0, split);
  const raw = token.slice(split + 1);
  if (raw.indexOf("=") >= 0) {
    return null;
  }
  return { key, raw };
}

module.exports = { splitTokens, parseUint, parsePair };
