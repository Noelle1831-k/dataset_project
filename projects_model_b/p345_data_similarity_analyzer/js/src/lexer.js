"use strict";

const TOKEN_MAX = 16;
const MAX_TOKENS = 24;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseUInt(text, low = 0, high = 10000) {
  if (typeof text !== "string" || text.length === 0 || !/^[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validName(text, limit = TOKEN_MAX) {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function commandName(token) {
  return token ? token.toUpperCase() : "";
}

function normalizeMetric(text) {
  if (typeof text !== "string") {
    return null;
  }
  const key = text.toLowerCase();
  return key === "jaccard" || key === "cosine" ? key : null;
}

module.exports = {
  TOKEN_MAX,
  MAX_TOKENS,
  tokenize,
  parseUInt,
  validName,
  commandName,
  normalizeMetric,
};
