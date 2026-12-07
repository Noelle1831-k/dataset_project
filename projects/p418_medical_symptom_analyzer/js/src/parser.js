"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseInteger(text, low, high) {
  if (!/^[+-]?[0-9]+$/.test(text)) {
    throw new ParseError("ARG");
  }
  const value = Number(text);
  const canonical = String(value);
  const plusCanonical = text[0] === "+" ? text.slice(1) : "";
  if (canonical !== text && canonical !== plusCanonical) {
    throw new ParseError("ARG");
  }
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function parseWord(text) {
  if (!text || text.length > 40) {
    throw new ParseError("ARG");
  }
  for (const ch of text) {
    if (!/[A-Za-z0-9_-]/.test(ch)) {
      throw new ParseError("ARG");
    }
  }
  return text;
}

function parseCsv(text) {
  if (!text) {
    throw new ParseError("EMPTY");
  }
  const pieces = text.split(",");
  if (pieces.length > 16) {
    throw new ParseError("RANGE");
  }
  const values = [];
  for (let index = 0; index < pieces.length; index += 1) {
    const token = parseWord(pieces[index].trim().toLowerCase());
    if (!values.includes(token)) {
      values.push(token);
    }
  }
  if (values.length === 0) {
    throw new ParseError("EMPTY");
  }
  return values;
}

function parseSeverity(text) {
  return parseInteger(text, 1, 5);
}

function parseCost(text) {
  return parseInteger(text, 0, 1000000);
}

function parseCaseId(text) {
  return parseWord(text);
}

module.exports = {
  ParseError,
  parseInteger,
  parseWord,
  parseCsv,
  parseSeverity,
  parseCost,
  parseCaseId,
};
