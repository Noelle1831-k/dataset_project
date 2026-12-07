"use strict";

const SKU_PATTERN = /^[A-Z0-9_]{1,12}$/;
const DIGITS_PATTERN = /^[+]?[0-9]+$/;

class LexFailure extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeNonNegative(text) {
  if (!DIGITS_PATTERN.test(text)) {
    throw new LexFailure("ERR ARG");
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value > 1e18) {
    throw new LexFailure("ERR ARG");
  }
  return value;
}

function decodeSku(text) {
  if (!SKU_PATTERN.test(text)) {
    throw new LexFailure("ERR ARG");
  }
  return text;
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      throw new LexFailure("ERR SYNTAX");
    }
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexFailure("ERR SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function parseCommand(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { command: null, fields: {} };
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      throw new LexFailure("ERR SYNTAX");
    }
    return { command, fields: {}, stop: true };
  }
  return { command, fields: parseFields(tokens.slice(1)) };
}

function requireKeys(fields, required) {
  const allowed = new Set(required);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new LexFailure("ERR SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexFailure("ERR SYNTAX");
    }
  }
}

module.exports = {
  LexFailure,
  splitTokens,
  decodeNonNegative,
  decodeSku,
  parseFields,
  parseCommand,
  requireKeys,
};
