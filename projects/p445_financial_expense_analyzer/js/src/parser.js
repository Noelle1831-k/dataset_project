"use strict";
// Line tokenizer and strict canonical integer parsing.

const MAX_AMOUNT = 100000000;
const MAX_ID = 1000000;
const MAX_DAY = 365;
const MAX_TOP = 100;
const MAX_CAT = 12;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  const parts = text.replace(/\t/g, " ").split(" ");
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseUint(text, limit) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (!/^[0-9]+$/.test(text)) {
    return null;
  }
  if (text.length > 1 && text[0] === "0") {
    return null;
  }
  let value = 0;
  for (let index = 0; index < text.length; index += 1) {
    const digit = text.charCodeAt(index) - 48;
    value = value * 10 + digit;
    if (value > limit) {
      return null;
    }
  }
  return value;
}

function parseId(text) {
  const value = parseUint(text, MAX_ID);
  if (value === null || value < 1) {
    return null;
  }
  return value;
}

function validCat(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_CAT) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 65 || code > 90) {
      return false;
    }
  }
  return true;
}

function parseK(text) {
  const value = parseUint(text, MAX_TOP);
  if (value === null || value < 1) {
    return null;
  }
  return value;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  MAX_AMOUNT,
  MAX_ID,
  MAX_DAY,
  MAX_TOP,
  MAX_CAT,
  tokenize,
  parseUint,
  parseId,
  validCat,
  parseK,
  arity,
};
