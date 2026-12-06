"use strict";

const ID_PATTERN = /^[A-Za-z0-9_]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body.charCodeAt(i);
    if (ch < 48 || ch > 57) {
      return null;
    }
  }
  return sign * parseInt(body, 10);
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 16) {
    return false;
  }
  return ID_PATTERN.test(text);
}

function checkArity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  tokenize,
  parseInteger,
  parseBounded,
  validId,
  checkArity,
};
