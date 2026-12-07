"use strict";

const MAX_ID_LEN = 12;
const MAX_TAG_LEN = 10;
const MAX_LANG_LEN = 6;
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const raw = line.split(/\s+/);
  const out = [];
  for (const part of raw) {
    if (part.length > 0) {
      out.push(part);
    }
  }
  return out;
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text.length === 0 || text.length > 9) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
  }
  if (start === 1 && text[0] === "-") {
    value = -value;
  }
  if (value > INT_LIMIT || value < -INT_LIMIT) {
    return null;
  }
  return value;
}

function checkName(text, maxLen) {
  if (text === undefined || text === null || text.length === 0 || text.length > maxLen) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code >= 97 && code <= 122) {
      continue;
    }
    if (code >= 48 && code <= 57) {
      continue;
    }
    if (text[i] === "_" || text[i] === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validId(text) {
  return checkName(text, MAX_ID_LEN);
}

function validTag(text) {
  return checkName(text, MAX_TAG_LEN);
}

function validLang(text) {
  if (text === undefined || text === null || text.length < 2 || text.length > MAX_LANG_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 97 || code > 122) {
      return false;
    }
  }
  return true;
}

function validText(text, maxLen) {
  if (text === undefined || text === null || text.length === 0 || text.length > maxLen) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 32 || code > 126) {
      return false;
    }
  }
  return true;
}

function inRange(value, low, high) {
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  MAX_ID_LEN,
  MAX_TAG_LEN,
  MAX_LANG_LEN,
  INT_LIMIT,
  tokenize,
  parseIntStrict,
  validId,
  validTag,
  validLang,
  validText,
  inRange,
};
