"use strict";

const MAX_TOKEN = 64;

function splitFields(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function isToken(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const code = value.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseIntToken(token, low, high) {
  if (typeof token !== "string" || !/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function hasCount(tokens, expected) {
  return tokens.length === expected;
}

function requireToken(token) {
  return isToken(token) ? token : null;
}

module.exports = { splitFields, isToken, parseIntToken, hasCount, requireToken, MAX_TOKEN };
