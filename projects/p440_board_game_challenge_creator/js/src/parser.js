"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (text === "" || !/^[+-]?\d+$/.test(text)) {
    throw new ParseError("BAD_ARGS");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function parseId(text) {
  if (text.length < 1 || text.length > 16) {
    throw new ParseError("BAD_ID");
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!/[A-Za-z0-9_-]/.test(ch)) {
      throw new ParseError("BAD_ID");
    }
  }
  return text;
}

function parseFlag(text) {
  if (text === "0") {
    return 0;
  }
  if (text === "1") {
    return 1;
  }
  throw new ParseError("BAD_FLAG");
}

function parseClaimList(text, known) {
  if (text === "-") {
    return [];
  }
  const claims = [];
  const seen = new Set();
  const parts = text.split(",");
  for (let i = 0; i < parts.length; i += 1) {
    const mid = parseId(parts[i]);
    if (seen.has(mid)) {
      throw new ParseError("DUP_CLAIM");
    }
    if (!known.has(mid)) {
      throw new ParseError("UNKNOWN_MISSION");
    }
    seen.add(mid);
    claims.push(mid);
  }
  return claims;
}

function needCount(tokens, count) {
  if (tokens.length !== count) {
    throw new ParseError("BAD_ARGS");
  }
}

module.exports = {
  ParseError,
  tokenize,
  parseInt: parseInteger,
  parseId,
  parseFlag,
  parseClaimList,
  needCount,
};
