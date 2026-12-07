"use strict";

const MAX_VALUES = 512;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text, low, high) {
  if (text.length === 0) {
    throw new ParseError("BAD_INT");
  }
  let sign = 1;
  let body = text;
  if (text[0] === "+" || text[0] === "-") {
    if (text[0] === "-") {
      sign = -1;
    }
    body = text.slice(1);
  }
  if (body.length === 0) {
    throw new ParseError("BAD_INT");
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw new ParseError("BAD_INT");
    }
  }
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function parseName(text) {
  if (text.length < 1 || text.length > 24) {
    throw new ParseError("BAD_NAME");
  }
  for (const ch of text) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_" || ch === "-")) {
      throw new ParseError("BAD_NAME");
    }
  }
  return text;
}

function parseValues(csv) {
  const parts = csv.split(",");
  if (parts.length < 2 || parts.length > MAX_VALUES) {
    throw new ParseError("BAD_VALUES");
  }
  const values = [];
  for (const part of parts) {
    if (part.length === 0) {
      throw new ParseError("BAD_VALUES");
    }
    try {
      values.push(parseInteger(part, -1000000, 1000000));
    } catch (error) {
      if (error.code === "RANGE") {
        throw new ParseError("BAD_VALUES");
      }
      throw error;
    }
  }
  return values;
}

module.exports = { ParseError, tokenize, parseInteger, parseName, parseValues };
