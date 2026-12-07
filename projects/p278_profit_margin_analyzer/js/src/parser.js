"use strict";

const MAX_MONEY = 1000000000;
const MAX_ID_LEN = 24;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseSignedInt(text) {
  if (text.length === 0) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    if (text[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > MAX_MONEY) {
      return null;
    }
  }
  return sign * value;
}

function parseMoney(text, minimum) {
  const value = parseSignedInt(text);
  if (value === null || value < minimum || value > MAX_MONEY) {
    return null;
  }
  return value;
}

function parsePositiveInt(text) {
  const value = parseSignedInt(text);
  if (value === null || value <= 0 || value > MAX_MONEY) {
    return null;
  }
  return value;
}

function isAsciiAlnum(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 48 && code <= 57) || (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function validId(text) {
  if (text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validCategory(text) {
  if (text.length === 0 || text.length > 16) {
    return false;
  }
  for (const ch of text) {
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validName(text) {
  if (text.length === 0 || text.length > 32) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  return { command: tokens[0], args: tokens.slice(1) };
}

module.exports = {
  MAX_MONEY,
  tokenize,
  parseSignedInt,
  parseMoney,
  parsePositiveInt,
  validId,
  validCategory,
  validName,
  parseCommand,
};
