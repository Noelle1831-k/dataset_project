"use strict";

const MAX_ID = 16;
const MAX_NAME = 20;
const MAX_N = 1000000;
const MAX_OPS = 100000000;
const MAX_SPACE = 100000000;
const INT_CEIL = 1e15;
const FIELDS = ["n", "ops", "space"];

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let text = token;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    text = text.slice(1);
  } else if (text[0] === "+") {
    text = text.slice(1);
  }
  if (text === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_CEIL) {
      return null;
    }
  }
  if (value === 0) {
    return 0;
  }
  return sign * value;
}

function validId(token) {
  if (token === undefined || token === null || token.length < 1 || token.length > MAX_ID) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if ((ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9")) {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validName(token) {
  if (token === undefined || token === null || token.length < 1 || token.length > MAX_NAME) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function fieldOf(token) {
  if (token === "n" || token === "ops" || token === "space") {
    return token;
  }
  return null;
}

function inMetricBounds(field, value) {
  if (field === "n") {
    return value >= 1 && value <= MAX_N;
  }
  if (field === "ops") {
    return value >= 0 && value <= MAX_OPS;
  }
  if (field === "space") {
    return value >= 0 && value <= MAX_SPACE;
  }
  return false;
}

module.exports = {
  MAX_ID,
  MAX_NAME,
  MAX_N,
  MAX_OPS,
  MAX_SPACE,
  FIELDS,
  tokenize,
  parseInteger,
  validId,
  validName,
  fieldOf,
  inMetricBounds,
};
