"use strict";

const MAX_ID_LEN = 16;
const MAX_NAME_LEN = 32;
const PARSE_LIMIT = 100000000;

function tokenize(line) {
  if (line === null || line === undefined) {
    return [];
  }
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isWordChar(ch) {
  if (isDigit(ch)) {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return ch === "_" || ch === "-";
}

function parseIntStrict(text) {
  if (text === null || text === undefined || text.length === 0) {
    return { ok: false, value: 0 };
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  } else if (text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return { ok: false, value: 0 };
  }
  let total = 0;
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (!isDigit(ch)) {
      return { ok: false, value: 0 };
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > PARSE_LIMIT) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: sign * total };
}

function validId(text) {
  if (text === null || text === undefined) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isWordChar(text[i])) {
      return false;
    }
  }
  return true;
}

function validName(text) {
  if (text === null || text === undefined) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_NAME_LEN) {
    return false;
  }
  const first = text[0];
  if (!((first >= "a" && first <= "z") || (first >= "A" && first <= "Z"))) {
    return false;
  }
  for (let i = 1; i < text.length; i += 1) {
    if (!isWordChar(text[i])) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { verb: null, args: [] };
  }
  return { verb: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  parseCommand,
  parseIntStrict,
  tokenize,
  validId,
  validName,
};
