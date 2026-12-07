"use strict";

const MAX_TOKENS = 12;
const MIN_TOKENS = 3;
const TOKEN_LEN = 16;
const FILE_LEN = 64;

function splitFields(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high, out) {
  if (typeof text !== "string" || !/^[+-]?\d{1,10}$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validName(text, limit) {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) {
    return false;
  }
  const chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./-";
  for (let index = 0; index < text.length; index += 1) {
    if (chars.indexOf(text[index]) < 0) {
      return false;
    }
  }
  return true;
}

function validPrefix(text) {
  if (text === "*") {
    return true;
  }
  return validName(text, FILE_LEN);
}

function validToken(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > TOKEN_LEN) {
    return false;
  }
  const chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
  for (let index = 0; index < text.length; index += 1) {
    if (chars.indexOf(text[index]) < 0) {
      return false;
    }
  }
  return true;
}

function parseTokens(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 240) {
    return null;
  }
  const parts = raw.split(",");
  if (parts.length < MIN_TOKENS || parts.length > MAX_TOKENS) {
    return null;
  }
  for (const part of parts) {
    if (!validToken(part)) {
      return null;
    }
  }
  return parts;
}

module.exports = {
  MAX_TOKENS, MIN_TOKENS, TOKEN_LEN, FILE_LEN,
  splitFields, parseInteger, validName, validPrefix, parseTokens,
};
