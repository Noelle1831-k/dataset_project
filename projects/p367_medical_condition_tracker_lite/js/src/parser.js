"use strict";

const NAME_MAX = 40;
const SEV_MIN = 0;
const SEV_MAX = 10;
const DUR_MIN = 0;
const DUR_MAX = 100000;

function tokenize(line) {
  const parts = line.trim().split(" ");
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      out.push(parts[i]);
    }
  }
  return out;
}

function isToken(text) {
  if (text === undefined || text === null || text === "") {
    return false;
  }
  if (text.length > NAME_MAX) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const code = text.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (alpha || digit) {
      continue;
    }
    if (ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseStrictInt(text, lo, hi) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-" || body[0] === "+") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  if (body.length > 12) {
    return null;
  }
  let digits = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    digits = digits * 10 + (code - 48);
  }
  const value = sign * digits;
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  return parseStrictInt(text, 1, 1000000000);
}

function parseFilter(text) {
  if (text === undefined || text === null) {
    return "ACTIVE";
  }
  const upper = text.toUpperCase();
  if (upper === "ACTIVE" || upper === "RESOLVED" || upper === "ALL") {
    return upper;
  }
  return null;
}

module.exports = {
  NAME_MAX,
  SEV_MIN,
  SEV_MAX,
  DUR_MIN,
  DUR_MAX,
  tokenize,
  isToken,
  parseStrictInt,
  parsePositive,
  parseFilter
};
