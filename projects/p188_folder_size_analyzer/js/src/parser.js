"use strict";

const MAX_NAME = 64;
const INT_LIMIT = 2000000000;

function tokenize(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((part) => part.length > 0);
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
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
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      return null;
    }
  }
  return sign * value;
}

function parseNonneg(text) {
  const value = parseInteger(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parseId(text) {
  const value = parseInteger(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseParent(text) {
  if (text === "-") {
    return 0;
  }
  return parseId(text);
}

function validName(text) {
  if (text === undefined || text === null || text.length === 0 || text.length > MAX_NAME) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126 || text[i] === "/") {
      return false;
    }
  }
  return true;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

module.exports = {
  MAX_NAME,
  INT_LIMIT,
  tokenize,
  parseInteger,
  parseNonneg,
  parseId,
  parseParent,
  validName,
  commandOf,
};
