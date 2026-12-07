"use strict";

const MAX_ID_LEN = 8;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function asciiDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let negative = false;
  let body = text;
  if (text[0] === "-") {
    negative = true;
    body = text.slice(1);
    if (body === "") {
      return null;
    }
  }
  if (!asciiDigits(body)) {
    return null;
  }
  if (body.length > 1 && body[0] === "0") {
    return null;
  }
  const value = Number(body);
  return negative ? -value : value;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  const first = text.charCodeAt(0);
  if (first < 97 || first > 122) {
    return false;
  }
  for (let i = 1; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  return { name: tokens[0], args: tokens.slice(1) };
}

module.exports = {
  MAX_ID_LEN,
  tokenize,
  parseInteger,
  parseRange,
  validId,
  parseCommand,
};
