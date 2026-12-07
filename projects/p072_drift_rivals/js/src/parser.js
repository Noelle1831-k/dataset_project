"use strict";

// Line tokenizer plus strict integer and argument validation helpers.

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function toInt(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const text = tok.trim();
  if (text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, lo, hi) {
  if (value === null || value === undefined) {
    return false;
  }
  if (value < lo) {
    return false;
  }
  if (value > hi) {
    return false;
  }
  return true;
}

function parseBounded(tok, lo, hi) {
  const value = toInt(tok);
  if (!inRange(value, lo, hi)) {
    return null;
  }
  return value;
}

function isName(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > 24) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function tdiv(num, den) {
  // Truncate toward zero so every language agrees on signed division.
  if (den <= 0) {
    return 0;
  }
  if (num >= 0) {
    return Math.floor(num / den);
  }
  return -Math.floor(-num / den);
}

module.exports = { tokenize, toInt, inRange, parseBounded, isName, tdiv };
