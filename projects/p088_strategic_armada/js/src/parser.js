"use strict";

const MAX_TOKEN_LEN = 64;
const MAX_INT_DIGITS = 9;
const SECTOR_MIN = 0;
const SECTOR_MAX = 9;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  const fields = trimmed.split(/\s+/);
  for (const raw of fields) {
    if (raw.length > MAX_TOKEN_LEN) {
      return null;
    }
  }
  return fields;
}

function is_valid_id(text) {
  if (!text || text.length > 8) {
    return false;
  }
  for (const ch of text) {
    const isDigit = ch >= "0" && ch <= "9";
    const isAlpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!isDigit && !isAlpha) {
      return false;
    }
  }
  return true;
}

function parse_int(text) {
  if (!text || text.length > MAX_INT_DIGITS) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  let value = 0;
  for (const ch of body) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function parse_bounded(text, low, high) {
  const value = parse_int(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parse_sector(text) {
  if (text === "*") {
    return -1;
  }
  return parse_bounded(text, SECTOR_MIN, SECTOR_MAX);
}

function parse_class(text) {
  if (!text || text.length > 8) {
    return null;
  }
  return text.toUpperCase();
}

module.exports = {
  MAX_TOKEN_LEN,
  MAX_INT_DIGITS,
  SECTOR_MIN,
  SECTOR_MAX,
  tokenize,
  is_valid_id,
  parse_int,
  parse_bounded,
  parse_sector,
  parse_class,
};
