"use strict";
const MAX_TEXT = 16;
const TEXT_PATTERN = /^[a-z0-9_-]+$/;

class TokenError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validKey(key) {
  return /^[a-z][a-z0-9_-]*$/.test(key);
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return null;
  }
  const command = parts[0].toUpperCase();
  const tokens = {};
  for (const raw of parts.slice(1)) {
    if (!raw.includes("=")) {
      throw new TokenError("SYNTAX");
    }
    const split = raw.indexOf("=");
    const key = raw.slice(0, split);
    const value = raw.slice(split + 1);
    if (!validKey(key) || value.length === 0) {
      throw new TokenError("BAD_ARG");
    }
    if (Object.prototype.hasOwnProperty.call(tokens, key)) {
      throw new TokenError("DUPLICATE");
    }
    if (value.length > MAX_TEXT) {
      throw new TokenError("BOUNDS");
    }
    tokens[key] = value;
  }
  return { command, tokens };
}

function parseInteger(value, low, high) {
  if (!/^[0-9]+$/.test(value)) {
    throw new TokenError("BAD_ARG");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new TokenError("BOUNDS");
  }
  return number;
}

function parseText(value) {
  if (value.length < 1 || value.length > MAX_TEXT) {
    throw new TokenError("BOUNDS");
  }
  if (!TEXT_PATTERN.test(value)) {
    throw new TokenError("BAD_ARG");
  }
  return value;
}

function parseChoice(value, choices) {
  if (!choices.includes(value)) {
    throw new TokenError("BAD_ARG");
  }
  return value;
}

module.exports = { TokenError, tokenize, parseInteger, parseText, parseChoice };
