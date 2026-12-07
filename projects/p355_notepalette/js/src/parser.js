"use strict";

const CATEGORIES = ["warm", "cool", "pastel", "neutral"];
const HEX_DIGITS = "0123456789ABCDEF";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(tok, lo, hi) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let i = 0;
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    i += 1;
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseHex(tok) {
  if (tok === undefined || tok === null || tok.length !== 7 || tok[0] !== "#") {
    return null;
  }
  const body = tok.slice(1).toUpperCase();
  for (let i = 0; i < 6; i += 1) {
    if (!HEX_DIGITS.includes(body[i])) {
      return null;
    }
  }
  const value = parseInt(body, 16);
  return [(value >> 16) & 255, (value >> 8) & 255, value & 255];
}

function validName(tok) {
  if (tok === undefined || tok === null || tok.length < 1 || tok.length > 20) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (letter || digit || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseNote(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > 24) {
    return null;
  }
  if (tok === "-") {
    return "";
  }
  if (/\s/.test(tok)) {
    return null;
  }
  return tok;
}

function parseCategory(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (CATEGORIES.includes(tok)) {
    return tok;
  }
  return null;
}

function arity(toks, low, high) {
  return toks.length - 1 >= low && toks.length - 1 <= high;
}

module.exports = {
  CATEGORIES, tokenize, parseUint, parseHex, validName, parseNote,
  parseCategory, arity
};
