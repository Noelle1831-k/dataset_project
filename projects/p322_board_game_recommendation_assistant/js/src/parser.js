"use strict";

const MAX_ID_LEN = 20;
const MAX_NAME_LEN = 31;
const MAX_THEME_LEN = 20;
const MAX_INT_MAGNITUDE = 1000000000;

const F_NAME = 1;
const F_MINP = 2;
const F_MAXP = 3;
const F_DUR = 4;
const F_CX = 5;
const F_RATING = 6;
const F_THEME = 7;

const FIELD_BY_TOKEN = {
  name: F_NAME,
  minp: F_MINP,
  maxp: F_MAXP,
  dur: F_DUR,
  cx: F_CX,
  rating: F_RATING,
  theme: F_THEME,
};

function tokenize(line) {
  const tokens = [];
  let index = 0;
  while (index < line.length) {
    while (index < line.length && (line[index] === " " || line[index] === "\t" || line[index] === "\n" || line[index] === "\r")) {
      index += 1;
    }
    if (index >= line.length) {
      break;
    }
    let start = index;
    while (index < line.length && line[index] !== " " && line[index] !== "\t" && line[index] !== "\n" && line[index] !== "\r") {
      index += 1;
    }
    tokens.push(line.slice(start, index));
  }
  return tokens;
}

function isIdent(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (const ch of text) {
    const code = ch.codePointAt(0);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function isWord(text, limit) {
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  for (const ch of text) {
    const code = ch.codePointAt(0);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  if (text.length === 0) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.codePointAt(0) - 48);
    if (value > MAX_INT_MAGNITUDE) {
      return null;
    }
  }
  return sign * value;
}

function fieldId(token) {
  if (Object.prototype.hasOwnProperty.call(FIELD_BY_TOKEN, token)) {
    return FIELD_BY_TOKEN[token];
  }
  return 0;
}

function absInt(value) {
  if (value < 0) {
    return -value;
  }
  return value;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  MAX_THEME_LEN,
  F_NAME,
  F_MINP,
  F_MAXP,
  F_DUR,
  F_CX,
  F_RATING,
  F_THEME,
  tokenize,
  isIdent,
  isWord,
  parseIntStrict,
  fieldId,
  absInt,
};
