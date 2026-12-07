"use strict";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isIdent(text) {
  return /^[A-Za-z][A-Za-z0-9_]{0,11}$/.test(text);
}

function isTitle(text) {
  return /^[A-Za-z0-9_-]{1,20}$/.test(text);
}

function parseInteger(text, low, high) {
  if (!text || text.length > 12 || !/^-?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function upper(token) {
  return token.toUpperCase();
}

module.exports = { tokenize, isIdent, isTitle, parseInteger, upper };
