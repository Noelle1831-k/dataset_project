"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const INT_RE = /^[+-]?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function validId(text) {
  if (typeof text !== "string") {
    return false;
  }
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  return ID_RE.test(text);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    throw new CommandError("ARGS");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new CommandError("ARGS");
  }
  if (value < low || value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

function expectArgc(tokens, count) {
  if (tokens.length - 1 !== count) {
    throw new CommandError("SYNTAX");
  }
}

function expectId(text) {
  if (!validId(text)) {
    throw new CommandError("ARGS");
  }
  return text;
}

module.exports = {
  CommandError,
  tokenize,
  validId,
  parseInteger,
  expectArgc,
  expectId,
};
