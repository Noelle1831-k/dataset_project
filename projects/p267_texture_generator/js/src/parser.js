"use strict";

const MAX_DIM = 64;
const MAX_SEED = 999999;
const MAX_VALUE = 255;

function tokenize(line) {
  const clean = line.replace(/\r/g, " ").replace(/\t/g, " ");
  const raw = clean.split(" ");
  const parts = [];
  for (const piece of raw) {
    if (piece !== "") {
      parts.push(piece);
    }
  }
  return parts;
}

function parseUint(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let digits = "";
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    digits += ch;
  }
  const value = parseInt(digits, 10);
  return text[0] === "-" ? -value : value;
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0 || text.length > 16) {
    return false;
  }
  for (const ch of text) {
    const alnum = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
    if (alnum || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = { MAX_DIM, MAX_SEED, MAX_VALUE, tokenize, parseUint, validId, inRange, clamp };
