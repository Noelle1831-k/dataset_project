"use strict";

const MAX_LINE_FIELDS = 8;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    throw new LexError("NUMBER");
  }
  const start = text[0] === "-" ? 1 : 0;
  if (start === text.length) {
    throw new LexError("NUMBER");
  }
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      throw new LexError("NUMBER");
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseRequest(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  if (tokens.length - 1 > MAX_LINE_FIELDS) {
    throw new LexError("ARG");
  }
  const command = tokens[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals < 0) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key === "" || value === "" ||
        Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("ARG");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function validateFields(fields, allowed, required) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("ARG");
    }
  }
}

module.exports = {
  LexError,
  parseRequest,
  parseIntStrict,
  tokenize,
  validateFields,
};
