'use strict';

class LexError extends Error {}

function tokenize(line) {
  const text = String(line).trim();
  if (text.length === 0) return [];
  return text.split(/\s+/);
}

function normalize(token) {
  return token === undefined || token === null ? '' : String(token).toUpperCase();
}

function parseIntStrict(token, low, high) {
  if (typeof token !== 'string' || !/^[+-]?\d+$/.test(token)) return null;
  if (token === '+' || token === '-') return null;
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function parseRollback(tokens) {
  if (tokens.length === 0) return 1;
  if (tokens.length !== 1) return null;
  return parseIntStrict(tokens[0], 1, 1000000);
}

function parseLimit(tokens) {
  if (tokens.length === 0) return null;
  if (tokens.length !== 1) return false;
  return parseIntStrict(tokens[0], 0, 1000000);
}

module.exports = { LexError, tokenize, normalize, parseIntStrict, parseRollback, parseLimit };
