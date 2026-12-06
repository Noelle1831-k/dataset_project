"use strict";
const MAX_AMOUNT = 1000000000000;
const MAX_ID = 1000000000;
const MAX_DAY = 31;
const MAX_CATEGORY = 15;

function tokenize(line) {
  const clean = line.trim();
  if (clean.length === 0) {
    return [];
  }
  return clean.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (token === undefined || token.length === 0 || token[0] === "-") {
    return null;
  }
  for (let i = 0; i < token.length; i++) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  if (token.length > 1 && token[0] === "0") {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validCategory(token) {
  if (token.length === 0 || token.length > MAX_CATEGORY) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(token);
}

function validKind(token) {
  return token === "IN" || token === "EX";
}

module.exports = { MAX_AMOUNT, MAX_ID, MAX_DAY, MAX_CATEGORY,
  tokenize, parseInteger, validCategory, validKind };
