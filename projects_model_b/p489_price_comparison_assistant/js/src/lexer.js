"use strict";

const MAX_TOKENS = 32;
const IDENT_PATTERN = /^[A-Za-z0-9_-]+$/;
const INTEGER_PATTERN = /^-?[0-9]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function normalizeCommand(raw) {
  return raw.toUpperCase();
}

function parseIntStrict(raw) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > 12) {
    return null;
  }
  if (!INTEGER_PATTERN.test(raw)) {
    return null;
  }
  const value = parseInt(raw, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function splitPair(token) {
  if (typeof token !== "string") {
    return null;
  }
  const index = token.indexOf("=");
  if (index <= 0 || index !== token.lastIndexOf("=") || index === token.length - 1) {
    return null;
  }
  return { key: token.slice(0, index), value: token.slice(index + 1) };
}

function validIdent(raw, maxLen) {
  return typeof raw === "string" && raw.length > 0 && raw.length <= maxLen &&
    IDENT_PATTERN.test(raw);
}

function tokenBudgetOk(tokens) {
  return tokens.length > 0 && tokens.length <= MAX_TOKENS;
}

module.exports = {
  MAX_TOKENS,
  tokenize,
  normalizeCommand,
  parseIntStrict,
  splitPair,
  validIdent,
  tokenBudgetOk,
};
