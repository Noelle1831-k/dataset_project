"use strict";

const MAX_ID = 1000000000;
const MAX_BYTES = 1000000000;
const MAX_PORT = 65535;
const MAX_FLAGS = 15;
const MAX_COUNT = 1000000;
const NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function isName(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (NAME_CHARS.indexOf(text[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseStrictInt(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "-") {
    negative = true;
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  let value = parseInt(body, 10);
  if (negative) {
    value = -value;
  }
  if (value > MAX_ID || value < -MAX_ID) {
    return null;
  }
  return value;
}

function parseBounded(tokens, index, low, high) {
  if (index >= tokens.length) {
    return null;
  }
  const value = parseStrictInt(tokens[index]);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function expectCount(tokens, wanted) {
  return tokens.length === wanted;
}

function classifyError(tokens, index, low, high) {
  if (index >= tokens.length) {
    return "ERR ARGS";
  }
  const value = parseStrictInt(tokens[index]);
  if (value === null) {
    return "ERR NUM";
  }
  if (value < low || value > high) {
    return "ERR RANGE";
  }
  return null;
}

module.exports = {
  MAX_ID,
  MAX_BYTES,
  MAX_PORT,
  MAX_FLAGS,
  MAX_COUNT,
  tokenize,
  isName,
  parseStrictInt,
  parseBounded,
  expectCount,
  classifyError,
};
