"use strict";

const MIN_DAY = 1;
const MAX_DAY = 10000;
const MAX_SEVERITY = 10;
const MAX_DURATION = 1440;
const MAX_SYM_LEN = 16;

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  } else if (text[0] === "+") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  let value = 0;
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function isSym(text) {
  if (text.length < 1 || text.length > MAX_SYM_LEN) {
    return false;
  }
  const first = text.charCodeAt(0);
  if (first < 97 || first > 122) {
    return false;
  }
  for (let index = 1; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function validDay(value) {
  return value !== null && value >= MIN_DAY && value <= MAX_DAY;
}

function validSeverity(value) {
  return value !== null && value >= 0 && value <= MAX_SEVERITY;
}

function validDuration(value) {
  return value !== null && value >= 0 && value <= MAX_DURATION;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

module.exports = {
  parseInteger,
  isSym,
  validDay,
  validSeverity,
  validDuration,
  tokenize,
};
