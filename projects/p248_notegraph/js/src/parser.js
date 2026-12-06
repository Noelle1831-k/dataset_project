"use strict";

const COLORS = ["red", "blue", "green", "amber", "violet"];
const NAME_RE = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const trimmed = line.replace(/\r/g, "").trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/[ \t]+/);
}

function parseInteger(text) {
  if (text === null || text === undefined || text.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    index = 1;
  }
  const digits = text.length - index;
  if (digits < 1 || digits > 9) {
    return null;
  }
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index) - 48;
    if (code < 0 || code > 9) {
      return null;
    }
    value = value * 10 + code;
    index += 1;
  }
  return sign * value;
}

function fieldOk(text, low, high) {
  if (text === null || text === undefined) {
    return false;
  }
  if (text.length < low || text.length > high) {
    return false;
  }
  return NAME_RE.test(text);
}

function validId(text) {
  return fieldOk(text, 1, 16);
}

function validTitle(text) {
  return fieldOk(text, 1, 24);
}

function validLabel(text) {
  return fieldOk(text, 1, 16);
}

function validColor(text) {
  return COLORS.indexOf(text) >= 0;
}

function clampInt(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { COLORS, tokenize, parseInteger, fieldOk, validId, validTitle, validLabel, validColor, clampInt };
