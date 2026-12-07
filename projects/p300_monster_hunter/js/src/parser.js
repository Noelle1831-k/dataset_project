"use strict";

const MAX_TOKEN_LEN = 32;

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i++) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\v" || ch === "\f") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > MAX_TOKEN_LEN) {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  for (let i = start; i < token.length; i++) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseArgs(tokens, count) {
  if (tokens.length - 1 !== count) {
    return null;
  }
  const values = [];
  for (let i = 1; i <= count; i += 1) {
    const value = parseInteger(tokens[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function err(code) {
  return ["ERR " + code];
}

module.exports = { tokenize, parseInteger, parseArgs, inRange, err };
