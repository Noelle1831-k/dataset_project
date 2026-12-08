"use strict";

const WORD_MIN = 1;
const WORD_MAX = 16;
const WORD_PATTERN = /^[A-Za-z0-9_.-]+$/;
const INTEGER_PATTERN = /^-?[0-9]+$/;
const SORT_KEYS = new Set(["len", "start", "end", "priority", "score", "id"]);
const ORDERS = new Set(["asc", "desc"]);

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeInt(token) {
  if (typeof token !== "string" || !INTEGER_PATTERN.test(token)) {
    return undefined;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : undefined;
}

function decodeWord(token) {
  if (typeof token !== "string") return undefined;
  if (token.length < WORD_MIN || token.length > WORD_MAX) return undefined;
  return WORD_PATTERN.test(token) ? token : undefined;
}

function isSortKey(token) {
  return SORT_KEYS.has(token);
}

function isOrder(token) {
  return ORDERS.has(token);
}

function decodeLimit(token, maximum = 100) {
  const value = decodeInt(token);
  if (value === undefined || value < 1 || value > maximum) return undefined;
  return value;
}

module.exports = {
  tokenize,
  decodeInt,
  decodeWord,
  isSortKey,
  isOrder,
  decodeLimit,
};
