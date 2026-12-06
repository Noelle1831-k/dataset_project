"use strict";

const MAX_NAME = 16;
const VALID_STATUS = ["RACING", "FINISHED", "BUSTED", "ANY"];

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function parse_int(text, lo, hi) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "+") {
    body = body.slice(1);
  } else if (body[0] === "-") {
    negative = true;
    body = body.slice(1);
  }
  if (body === "" || body.length > 9) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  let value = Number(body);
  if (negative) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parse_name(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (text.length < 1 || text.length > MAX_NAME) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const isLetter = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
    const isDigit = ch >= "0" && ch <= "9";
    if (!isLetter && !isDigit && ch !== "_") {
      return null;
    }
  }
  return text;
}

function parse_flag(text) {
  if (text === "0") {
    return 0;
  }
  if (text === "1") {
    return 1;
  }
  return null;
}

function parse_status(text) {
  if (text === undefined || text === null) {
    return "ANY";
  }
  const upper = text.toUpperCase();
  if (VALID_STATUS.includes(upper)) {
    return upper;
  }
  return null;
}

function arity(parts, expected) {
  return parts.length === expected;
}

module.exports = {
  tokenize,
  parse_int,
  parse_name,
  parse_flag,
  parse_status,
  arity,
};
