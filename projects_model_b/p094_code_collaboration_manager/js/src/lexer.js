"use strict";

const IDENT_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const INTEGER_PATTERN = /^-?(0|[1-9][0-9]*)$/;

function lexError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    throw lexError("SYNTAX");
  }
  return tokens[0].toUpperCase();
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const raw of tokens) {
    const at = raw.indexOf("=");
    if (at < 1 || at === raw.length - 1) {
      throw lexError("SYNTAX");
    }
    const key = raw.slice(0, at).toLowerCase();
    const value = raw.slice(at + 1);
    if (!allowed.includes(key)) {
      throw lexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw lexError("ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseInteger(raw, minimum, maximum) {
  const text = raw.trim();
  if (!INTEGER_PATTERN.test(text)) {
    throw lexError("ARG");
  }
  const value = Number(text);
  if (value < minimum || value > maximum) {
    throw lexError("RANGE");
  }
  return value;
}

function parseIdent(raw, maxLength) {
  const limit = maxLength === undefined ? 16 : maxLength;
  if (raw.length > limit || !IDENT_PATTERN.test(raw)) {
    throw lexError("ARG");
  }
  return raw;
}

function requireKeys(pairs, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw lexError("SYNTAX");
    }
  }
  return pairs;
}

module.exports = {
  lexError,
  tokenize,
  parseCommand,
  parsePairs,
  parseInteger,
  parseIdent,
  requireKeys,
};
