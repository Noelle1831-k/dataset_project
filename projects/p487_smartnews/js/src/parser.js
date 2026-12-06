"use strict";
const ID_MAX = 15;
const INT_MAX = 1000000000;
const BLANKS = " \t\r\n\v\f";

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (BLANKS.indexOf(ch) >= 0) {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function isIdentifier(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > ID_MAX) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !upper && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    pos = 1;
  }
  if (pos >= text.length) {
    return null;
  }
  let value = 0;
  while (pos < text.length) {
    const ch = text[pos];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_MAX) {
      return null;
    }
    pos += 1;
  }
  return sign * value;
}

function parseRanged(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

module.exports = {
  ID_MAX,
  INT_MAX,
  tokenize,
  isIdentifier,
  parseInteger,
  parseRanged,
  commandOf,
};
