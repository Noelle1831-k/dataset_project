"use strict";

const MAX_TOKEN_LEN = 16;
const MAX_INT_LEN = 12;

function tokenOk(text) {
  if (text.length < 1 || text.length > MAX_TOKEN_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower && text[i] !== "_" && text[i] !== "-") {
      return false;
    }
  }
  return true;
}

function asInt(text) {
  if (text.length < 1 || text.length > MAX_INT_LEN) {
    return null;
  }
  let index = 0;
  let negative = false;
  if (text[0] === "-") {
    negative = true;
    index = 1;
    if (text.length === 1) {
      return null;
    }
  }
  let value = 0;
  for (; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return negative ? -value : value;
}

function parseLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = { tokenOk, asInt, parseLine, inRange };
