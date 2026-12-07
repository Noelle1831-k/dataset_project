"use strict";

const MAX_TOKEN = 24;
const MAX_MONEY = 1000000000;
const ALPHA = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const DIGITS = "0123456789";
const PUNCT = "_-.";

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function isIdentifier(value) {
  if (!value || value.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const ch = value[i];
    if (!ALPHA.includes(ch) && !DIGITS.includes(ch) && !PUNCT.includes(ch)) {
      return false;
    }
  }
  return true;
}

function requireIdentifier(value) {
  if (!isIdentifier(value)) {
    throw new InputError("ARG");
  }
  return value;
}

function parseInteger(value, low, high) {
  if (!value) {
    throw new InputError("ARG");
  }
  let index = value[0] === "-" ? 1 : 0;
  if (index === value.length) {
    throw new InputError("ARG");
  }
  while (index < value.length) {
    if (!DIGITS.includes(value[index])) {
      throw new InputError("ARG");
    }
    index += 1;
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new InputError("ARG");
  }
  return number;
}

function requireArity(tokens, count) {
  if (tokens.length !== count) {
    throw new InputError("SYNTAX");
  }
}

function decodeCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  if (!isIdentifier(command)) {
    throw new InputError("SYNTAX");
  }
  return { command, args: tokens.slice(1) };
}

module.exports = {
  MAX_TOKEN,
  MAX_MONEY,
  InputError,
  tokenize,
  isIdentifier,
  requireIdentifier,
  parseInteger,
  requireArity,
  decodeCommand,
};
