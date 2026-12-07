"use strict";

const MAX_MAGNITUDE = 1000000000000000;

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (text.length > 24) {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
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
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
  }
  if (value > MAX_MAGNITUDE) {
    return null;
  }
  if (start === 1) {
    value = -value;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  if (value < low) {
    return false;
  }
  if (value > high) {
    return false;
  }
  return true;
}

function validId(text) {
  if (typeof text !== "string") {
    return false;
  }
  if (text.length === 0 || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit) {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_MAGNITUDE,
  tokenize,
  parseInteger,
  inRange,
  validId,
};
