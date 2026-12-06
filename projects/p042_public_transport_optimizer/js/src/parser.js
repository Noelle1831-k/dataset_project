"use strict";

// Tokenizer and strict integer/id validation primitives.

const ID_MAX = 16;
const MAX_MINUTES = 100000;
const MAX_FARE = 100000;
const MAX_DIST = 100000;
const MAX_HOPS = 12;
const MAX_STOPS = 128;
const MAX_ROUTES = 512;
const MAX_HISTORY = 512;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isComment(tokens) {
  return tokens.length > 0 && tokens[0].startsWith("#");
}

function parseInteger(token) {
  if (token === undefined || token.length === 0 || token.length > 9) {
    return null;
  }
  let value = 0;
  for (let index = 0; index < token.length; index += 1) {
    const ch = token.charAt(index);
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return value;
}

function intInRange(value, low, high) {
  return value !== null && value !== undefined && value >= low && value <= high;
}

function validId(token) {
  if (token === undefined || token.length < 1 || token.length > ID_MAX) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token.charAt(index);
    const inside = (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!inside) {
      return false;
    }
  }
  return true;
}

module.exports = {
  ID_MAX,
  MAX_MINUTES,
  MAX_FARE,
  MAX_DIST,
  MAX_HOPS,
  MAX_STOPS,
  MAX_ROUTES,
  MAX_HISTORY,
  tokenize,
  isComment,
  parseInteger,
  intInRange,
  validId,
};
