"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.name = "LexError";
  }
}

const INT_PATTERN = /^[+-]?\d+$/;
const WORD_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeCommand(tokens) {
  if (tokens.length === 0) {
    throw new LexError("BAD_SYNTAX");
  }
  const name = tokens[0].toUpperCase();
  if (name === "EXIT" || name === "QUIT") {
    if (tokens.length !== 1) {
      throw new LexError("BAD_ARG");
    }
    return { name, fields: {} };
  }
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals < 0) {
      throw new LexError("BAD_SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("BAD_SYNTAX");
    }
    fields[key] = value;
  }
  return { name, fields };
}

function requireFields(fields, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new LexError("BAD_ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("BAD_ARG");
    }
  }
}

function parseInteger(token, low, high) {
  if (!INT_PATTERN.test(token)) {
    throw new LexError("BAD_ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function parseWord(token) {
  if (!WORD_PATTERN.test(token)) {
    throw new LexError("BAD_ARG");
  }
  return token;
}

module.exports = {
  LexError,
  decodeCommand,
  parseInteger,
  parseWord,
  requireFields,
  tokenize,
};
