"use strict";

const INT_LIMIT = 1000000000;

function trim(text) {
  return String(text === undefined ? "" : text).trim();
}

function splitFields(text) {
  if (text === undefined || text === null) {
    return [];
  }
  return String(text).split("|").map((part) => part.trim());
}

function parseInteger(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const token = String(text).trim();
  if (token.length === 0) {
    return null;
  }
  let sign = 1;
  let index = 0;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  let value = 0;
  while (index < token.length) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function validToken(text, limit) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function validId(text) {
  return validToken(text, 32);
}

function validCategory(text) {
  return validToken(text, 30);
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function commandSplit(line) {
  const text = trim(line);
  if (text.length === 0) {
    return { command: "", payload: "" };
  }
  let splitAt = -1;
  for (let index = 0; index < text.length; index += 1) {
    if (text[index] === " " || text[index] === "\t") {
      splitAt = index;
      break;
    }
    }
  if (splitAt < 0) {
    return { command: text.toUpperCase(), payload: "" };
  }
  return {
    command: text.slice(0, splitAt).toUpperCase(),
    payload: trim(text.slice(splitAt + 1)),
  };
}

module.exports = {
  trim,
  splitFields,
  parseInteger,
  validId,
  validCategory,
  parseRange,
  commandSplit,
};
