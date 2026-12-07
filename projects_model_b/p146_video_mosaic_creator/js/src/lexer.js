"use strict";

const COMMANDS = [
  "REGISTER",
  "REMOVE",
  "GRID",
  "LAYER",
  "FILTER",
  "RENDER",
  "ROLLBACK",
  "EXIT",
  "QUIT",
];
const DIGITS = "0123456789";
const LOWER = "abcdefghijklmnopqrstuvwxyz";
const ID_MAX_LEN = 16;
const TAG_MAX_LEN = 8;

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function isDecimal(token) {
  if (token === null || token === undefined || token === "") {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (!DIGITS.includes(token[i])) {
      return false;
    }
  }
  return token.length === 1 || token[0] !== "0";
}

function decodeInt(token) {
  if (!isDecimal(token) || token.length > 12) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < token.length; i += 1) {
    value = value * 10 + (token.charCodeAt(i) - 48);
  }
  return value;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function decodeClipId(token) {
  if (token === null || token === undefined) {
    return null;
  }
  if (token.length < 1 || token.length > ID_MAX_LEN) {
    return null;
  }
  if (!LOWER.includes(token[0])) {
    return null;
  }
  for (let i = 1; i < token.length; i += 1) {
    const ch = token[i];
    if (!LOWER.includes(ch) && !DIGITS.includes(ch) && ch !== "_") {
      return null;
    }
  }
  return token;
}

function decodeTag(token) {
  if (token === null || token === undefined) {
    return null;
  }
  if (token.length < 1 || token.length > TAG_MAX_LEN) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (!LOWER.includes(token[i])) {
      return null;
    }
  }
  return token;
}

function decodeCommand(token) {
  if (token === null || token === undefined) {
    return { name: null, known: false };
  }
  const name = token.toUpperCase();
  return { name, known: COMMANDS.includes(name) };
}

module.exports = {
  COMMANDS,
  tokenize,
  isDecimal,
  decodeInt,
  inRange,
  decodeClipId,
  decodeTag,
  decodeCommand,
};
