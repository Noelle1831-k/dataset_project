"use strict";

const MAX_AMOUNT = 1000000000;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.name = "ParseError";
  }
}

function parseInteger(token) {
  if (!token) {
    throw new ParseError("SYNTAX");
  }
  let body = token;
  if (body[0] === "-" || body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    throw new ParseError("SYNTAX");
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      throw new ParseError("SYNTAX");
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  if (token[0] === "-") {
    value = -value;
  }
  return value;
}

function parsePositive(token) {
  const value = parseInteger(token);
  if (value <= 0 || value > MAX_AMOUNT) {
    throw new ParseError("ARG");
  }
  return value;
}

function parseWord(token) {
  if (!token || token.length > 40) {
    throw new ParseError("SYNTAX");
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !digit) {
      throw new ParseError("SYNTAX");
    }
  }
  return token;
}

function splitLine(raw) {
  const text = raw.replace(/\r?\n$/u, "");
  const trimmed = text.split(/[ \t]+/u);
  const tokens = [];
  for (let i = 0; i < trimmed.length; i += 1) {
    if (trimmed[i].length > 0) {
      tokens.push(trimmed[i]);
    }
  }
  return tokens;
}

function checkArity(tokens, low, high) {
  const count = tokens.length - 1;
  if (count < low || count > high) {
    throw new ParseError("SYNTAX");
  }
  return true;
}

module.exports = { MAX_AMOUNT, ParseError, parseInteger, parsePositive, parseWord, splitLine, checkArity };
