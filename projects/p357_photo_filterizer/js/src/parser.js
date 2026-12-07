"use strict";

// Line tokenizer plus integer, identifier and filter-name validation helpers.

const FILTERS = ["bw", "sepia", "vintage", "invert", "artistic"];

function isSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\f" || ch === "\v";
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = [];
  let cursor = 0;
  while (cursor < trimmed.length) {
    while (cursor < trimmed.length && isSpace(trimmed[cursor])) {
      cursor += 1;
    }
    let start = cursor;
    while (cursor < trimmed.length && !isSpace(trimmed[cursor])) {
      cursor += 1;
    }
    if (start < cursor) {
      parts.push(trimmed.slice(start, cursor));
    }
  }
  return parts;
}

function isIntToken(tok) {
  if (tok === undefined || tok.length === 0) {
    return false;
  }
  let cursor = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    cursor = 1;
    if (tok.length === 1) {
      return false;
    }
  }
  while (cursor < tok.length) {
    const ch = tok[cursor];
    if (ch < "0" || ch > "9") {
      return false;
    }
    cursor += 1;
  }
  return true;
}

function parseInteger(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  return Number(tok);
}

function parseRange(tok, low, high) {
  const value = parseInteger(tok);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function isAsciiLetter(ch) {
  const lower = ch >= "a" && ch <= "z";
  const upper = ch >= "A" && ch <= "Z";
  return lower || upper;
}

function validId(tok) {
  if (tok === undefined || tok.length < 1 || tok.length > 16) {
    return false;
  }
  for (let idx = 0; idx < tok.length; idx += 1) {
    const ch = tok[idx];
    const digit = ch >= "0" && ch <= "9";
    if (!(isAsciiLetter(ch) || digit || ch === "_")) {
      return false;
    }
  }
  return true;
}

function parseFilter(tok) {
  for (let idx = 0; idx < FILTERS.length; idx += 1) {
    if (tok === FILTERS[idx]) {
      return FILTERS[idx];
    }
  }
  return null;
}

function arity(tokens, count) {
  return tokens.length === count;
}

module.exports = {
  FILTERS: FILTERS,
  tokenize: tokenize,
  isIntToken: isIntToken,
  parseInteger: parseInteger,
  parseRange: parseRange,
  validId: validId,
  parseFilter: parseFilter,
  arity: arity,
};
