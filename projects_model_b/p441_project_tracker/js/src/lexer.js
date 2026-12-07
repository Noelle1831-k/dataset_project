"use strict";

const MAX_TOKEN_LEN = 64;
const MAX_WORD_LEN = 32;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { verb: null, args: {}, error: null };
  }
  const verb = parts[0].toUpperCase();
  const args = {};
  for (const token of parts.slice(1)) {
    if (!token.includes("=")) {
      return { verb, args: {}, error: "SYNTAX" };
    }
    const eq = token.indexOf("=");
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (key === "" || value === "") {
      return { verb, args: {}, error: "ARG_MISSING" };
    }
    if (token.length > MAX_TOKEN_LEN) {
      return { verb, args: {}, error: "ARG_TOO_LONG" };
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { verb, args: {}, error: "ARG_DUPLICATE" };
    }
    args[key] = value;
  }
  return { verb, args, error: null };
}

function parseInteger(text, low, high) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseWord(text, maxLen = MAX_WORD_LEN) {
  if (!text || text.length > maxLen || !/^[A-Za-z0-9_-]+$/.test(text)) {
    return null;
  }
  return text;
}

function requireKeys(args, required, optional = []) {
  for (const key of Object.keys(args)) {
    if (!required.includes(key) && !optional.includes(key)) {
      return "ARG_UNKNOWN";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return "ARG_MISSING";
    }
  }
  return null;
}

module.exports = { tokenize, parseInteger, parseWord, requireKeys, MAX_WORD_LEN };
