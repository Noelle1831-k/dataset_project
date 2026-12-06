"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token, low, high, code = "ERR ARG") {
  if (!token) {
    throw new ParseError(code);
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    throw new ParseError(code);
  }
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      throw new ParseError(code);
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("ERR RANGE");
  }
  return value;
}

function parseWord(token, code = "ERR ARG") {
  if (!token || token.length > 40) {
    throw new ParseError(code);
  }
  if (/\s/.test(token)) {
    throw new ParseError(code);
  }
  return token;
}

function parseStatus(token) {
  const value = token.toLowerCase();
  if (!["all", "unread", "reading", "read"].includes(value)) {
    throw new ParseError("ERR ARG");
  }
  return value;
}

function parseField(token) {
  const value = token.toUpperCase();
  if (!["TITLE", "GENRE", "TOTAL", "PRIORITY"].includes(value)) {
    throw new ParseError("ERR ARG");
  }
  return value;
}

function requireCount(tokens, expected, code = "ERR SYNTAX") {
  if (tokens.length !== expected) {
    throw new ParseError(code);
  }
}

module.exports = {
  ParseError,
  splitLine,
  parseInteger,
  parseWord,
  parseStatus,
  parseField,
  requireCount,
};
