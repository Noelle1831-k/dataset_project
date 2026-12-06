"use strict";

const MAX_INT = 2147483647;

function tokenize(line) {
  return line.split(/\s+/).filter((piece) => piece.length > 0);
}

function parse_int(text) {
  if (typeof text !== "string") {
    return null;
  }
  let body = text;
  let negative = false;
  if (body.startsWith("-")) {
    negative = true;
    body = body.slice(1);
  } else if (body.startsWith("+")) {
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
  const limit = negative ? 2147483648 : MAX_INT;
  let value = 0;
  for (const ch of body) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > limit) {
      return null;
    }
  }
  return negative ? -value : value;
}

function parse_positive(text) {
  const value = parse_int(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parse_non_negative(text) {
  const value = parse_int(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parse_ident(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 16) {
    return null;
  }
  for (const ch of text) {
    const low = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!low && !digit && ch !== "_") {
      return null;
    }
  }
  return text;
}

function parse_priority(text) {
  const value = parse_int(text);
  if (value === null || value < 1 || value > 5) {
    return null;
  }
  return value;
}

module.exports = { tokenize, parse_int, parse_positive, parse_non_negative, parse_ident, parse_priority };
