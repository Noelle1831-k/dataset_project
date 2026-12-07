"use strict";

const ID_MAX = 16;
const NAME_MAX = 12;
const FIELDS = ["hue", "sat", "bri", "name"];

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAllowed(ch) {
  return (ch >= "a" && ch <= "z") || isDigit(ch) || ch === "_" || ch === "-";
}

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let body = token;
  const first = body.charAt(0);
  if (first === "+" || first === "-") {
    if (body.length === 1) {
      return null;
    }
    body = body.slice(1);
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body.charAt(i))) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function tokenOk(token, maxLen) {
  if (typeof token !== "string" || token.length < 1 || token.length > maxLen) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (!isAllowed(token.charAt(i))) {
      return null;
    }
  }
  return token;
}

function parseId(token) {
  return tokenOk(token, ID_MAX);
}

function parseName(token) {
  return tokenOk(token, NAME_MAX);
}

function parseField(token) {
  if (FIELDS.indexOf(token) >= 0) {
    return token;
  }
  return null;
}

module.exports = {
  ID_MAX, NAME_MAX, FIELDS,
  splitLine, parseIntStrict, inRange, parseId, parseName, parseField
};
