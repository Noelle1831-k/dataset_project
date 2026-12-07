"use strict";

const MAX_PARSE = 10 ** 15;
const CAT_BODY = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isBlank(line) {
  return line.trim().length === 0;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 18) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
  }
  if (value > MAX_PARSE) {
    return null;
  }
  return value;
}

function parseKind(text) {
  if (text === "I") {
    return "I";
  }
  if (text === "E") {
    return "E";
  }
  return null;
}

function validCat(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 15) {
    return false;
  }
  if (text === "ALL") {
    return false;
  }
  return CAT_BODY.test(text);
}

function validId(value) {
  return value !== null && value >= 1 && value <= 1000000000;
}

function validAmount(value) {
  return value !== null && value >= 1 && value <= 1000000000;
}

function validDay(value) {
  return value !== null && value >= 1 && value <= 366;
}

function validLimit(value) {
  return value !== null && value >= 1 && value <= 1000000000;
}

module.exports = {
  tokenize,
  isBlank,
  parseInteger,
  parseKind,
  validCat,
  validId,
  validAmount,
  validDay,
  validLimit,
};
