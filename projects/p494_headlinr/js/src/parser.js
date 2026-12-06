"use strict";

const MAX_WORDS = 1000;
const MAX_SCORE = 100;
const MAX_WEIGHT = 9;

function splitLine(line) {
  const cleaned = line.replace(/\r/g, "");
  const parts = cleaned.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function isIdent(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > 32) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    if (isDigit || isLower || isUpper) {
      continue;
    }
    if (ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseUint(tok, lo, hi) {
  if (typeof tok !== "string" || tok.length === 0) {
    return null;
  }
  if (tok.length > 9) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (tok[i] < "0" || tok[i] > "9") {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isInteger(value) || value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseFlag(tok) {
  if (tok === "0") {
    return 0;
  }
  if (tok === "1") {
    return 1;
  }
  return null;
}

function parseUpper(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return "";
  }
  return tok.toUpperCase();
}

function requireCount(tokens, minimum, maximum) {
  if (tokens.length < minimum) {
    return false;
  }
  if (maximum > 0 && tokens.length > maximum) {
    return false;
  }
  return true;
}

module.exports = {
  MAX_WORDS,
  MAX_SCORE,
  MAX_WEIGHT,
  splitLine,
  isIdent,
  parseUint,
  parseFlag,
  parseUpper,
  requireCount,
};
