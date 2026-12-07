"use strict";

// Tokenizing plus strict integer and keyword parsing for SafeScan.

const KINDS = ["FILE", "APP", "SYS"];
const HEX_DIGITS = "0123456789abcdef";
const ID_MAX = 9999;

function splitTokens(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  const tokens = text.split(/\s+/);
  return tokens.filter((token) => token.length > 0);
}

function parseIntStrict(token) {
  if (!token) {
    return { ok: false, value: 0 };
  }
  let body = token;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    body = token.slice(1);
    if (token[0] === "-") {
      sign = -1;
    }
  }
  if (!body) {
    return { ok: false, value: 0 };
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
  }
  const value = sign * Number(body);
  return { ok: true, value };
}

function parseBounded(token, low, high) {
  const parsed = parseIntStrict(token);
  if (!parsed.ok) {
    return { status: "syntax", value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { status: "range", value: 0 };
  }
  return { status: "ok", value: parsed.value };
}

function normalizeKind(token) {
  const kind = token.toUpperCase();
  let found = "";
  for (const known of KINDS) {
    if (kind === known) {
      found = known;
    }
  }
  return found;
}

function normalizeHash(token) {
  const text = token.toLowerCase();
  if (text.length < 4 || text.length > 16) {
    return "";
  }
  for (const ch of text) {
    if (!HEX_DIGITS.includes(ch)) {
      return "";
    }
  }
  return text;
}

function hasArity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  KINDS,
  ID_MAX,
  splitTokens,
  parseIntStrict,
  parseBounded,
  normalizeKind,
  normalizeHash,
  hasArity,
};
