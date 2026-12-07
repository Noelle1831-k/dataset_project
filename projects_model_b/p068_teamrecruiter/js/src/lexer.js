"use strict";
const IDENTIFIER_RE = /^[A-Za-z0-9_.-]+$/;
const INTEGER_RE = /^[+-]?[0-9]+$/;
const MAX_TOKEN = 32;

function tokenize(line) {
  return line.trim().split(/\s+/).filter(Boolean);
}

function parsePairs(tokens) {
  const pairs = {};
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    if ((token.match(/=/g) || []).length !== 1) {
      return { pairs: null, error: "ERR SYNTAX" };
    }
    const cut = token.indexOf("=");
    const key = token.slice(0, cut);
    const value = token.slice(cut + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, error: "ERR SYNTAX" };
    }
    pairs[key] = value;
  }
  return { pairs, error: null };
}

function parseInteger(text) {
  if (!INTEGER_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function decodeInt(pairs, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return { value: null, error: "ERR MISSING_ARG" };
  }
  const value = parseInteger(pairs[key]);
  if (value === null) {
    return { value: null, error: "ERR TYPE" };
  }
  if (value < low || value > high) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value, error: null };
}

function decodeOptionalInt(pairs, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return { value: fallback, error: null };
  }
  return decodeInt(pairs, key, low, high);
}

function identifierOk(text) {
  return Boolean(text) && text.length <= MAX_TOKEN && IDENTIFIER_RE.test(text);
}

function rejectUnknown(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return "ERR UNKNOWN_ARG";
    }
  }
  return null;
}

function hasOnlyKeys(pairs, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return "ERR MISSING_ARG";
    }
  }
  if (Object.keys(pairs).length !== keys.length) {
    return "ERR UNKNOWN_ARG";
  }
  return null;
}

function parseRequest(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  const decoded = parsePairs(tokens);
  return { command, pairs: decoded.pairs, error: decoded.error };
}

module.exports = {
  tokenize, parsePairs, parseInteger, decodeInt, decodeOptionalInt,
  identifierOk, rejectUnknown, hasOnlyKeys, parseRequest,
};
