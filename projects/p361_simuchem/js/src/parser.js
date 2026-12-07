"use strict";

const MAX_SPECIES = 64;
const MAX_RUNS = 512;

function tokenize(line) {
  const parts = line.split(/\s+/);
  const out = [];
  for (const part of parts) {
    if (part.length > 0) {
      out.push(part);
    }
  }
  return out;
}

function isSpaceLine(line) {
  if (line === null || line === undefined) {
    return true;
  }
  return line.trim().length === 0;
}

function parseIntStrict(tok) {
  if (tok === null || tok === undefined) {
    return null;
  }
  const text = tok.trim();
  if (text.length === 0) {
    return null;
  }
  let idx = 0;
  if (text[0] === "-" || text[0] === "+") {
    idx = 1;
    if (text.length === 1) {
      return null;
    }
  }
  for (let k = idx; k < text.length; k += 1) {
    const ch = text[k];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(text);
}

function parseBounded(tok, low, high) {
  const val = parseIntStrict(tok);
  if (val === null) {
    return null;
  }
  if (val < low || val > high) {
    return null;
  }
  return val;
}

function validId(tok) {
  if (tok === null || tok === undefined) {
    return false;
  }
  const n = tok.length;
  if (n < 1 || n > 16) {
    return false;
  }
  const head = tok[0];
  if (head < "a" || head > "z") {
    return false;
  }
  for (let k = 1; k < n; k += 1) {
    const ch = tok[k];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (lower || digit) {
      continue;
    }
    return false;
  }
  return true;
}

function parseVerdict(tok) {
  if (tok === null || tok === undefined) {
    return null;
  }
  const upper = tok.toUpperCase();
  if (upper === "EXERGIC" || upper === "ENDERGIC" || upper === "NEUTRAL") {
    return upper;
  }
  return null;
}

function parseKey(tok) {
  if (tok === null || tok === undefined) {
    return null;
  }
  const upper = tok.toUpperCase();
  const allowed = ["RATE", "YIELD", "ACTIVATION", "DELTA"];
  if (allowed.indexOf(upper) >= 0) {
    return upper;
  }
  return null;
}

module.exports = {
  MAX_SPECIES,
  MAX_RUNS,
  tokenize,
  isSpaceLine,
  parseIntStrict,
  parseBounded,
  validId,
  parseVerdict,
  parseKey
};
