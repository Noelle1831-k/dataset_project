"use strict";

const MAX_NAME_LEN = 16;
const MAX_RESOURCE = 999999;
const MAX_BUILDINGS = 200;
const MAX_UNITS = 5000;
const BUILD_LIMIT = 50;
const RECRUIT_LIMIT = 500;

class ArgError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/[\s]+/);
}

function requireArgs(tokens, expected) {
  if (tokens.length !== expected) {
    throw new ArgError("ARG_COUNT");
  }
}

function parseName(token) {
  if (!token || token.length > MAX_NAME_LEN || !isLetter(token[0])) {
    throw new ArgError("NAME");
  }
  for (const ch of token) {
    if (!(isLetter(ch) || isDigit(ch) || ch === "_")) {
      throw new ArgError("NAME");
    }
  }
  return token.toLowerCase();
}

function decodeInt(token, low, high) {
  if (!token || token.length === 0) {
    throw new ArgError("INT");
  }
  for (const ch of token) {
    if (!isDigit(ch)) {
      throw new ArgError("INT");
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ArgError("RANGE");
  }
  return value;
}

function parseChoice(token, allowed, code) {
  const upper = token.toUpperCase();
  if (!allowed.includes(upper)) {
    throw new ArgError(code);
  }
  return upper;
}

module.exports = {
  MAX_NAME_LEN,
  MAX_RESOURCE,
  MAX_BUILDINGS,
  MAX_UNITS,
  BUILD_LIMIT,
  RECRUIT_LIMIT,
  ArgError,
  isLetter,
  tokenize,
  requireArgs,
  parseName,
  decodeInt,
  parseChoice,
};
