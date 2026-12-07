"use strict";

const SURFACES = ["tarmac", "gravel", "snow"];
const WEATHERS = ["dry", "wet", "storm"];
const TIRES = ["soft", "medium", "hard"];
const STATUS_NAMES = ["ready", "racing", "finished", "retired"];
const ID_MAX = 16;
const NAME_MAX = 20;
const INT_TEXT_MAX = 12;

function tokenize(line) {
  const tokens = [];
  const pieces = line.trim().split(/\s+/);
  for (let i = 0; i < pieces.length; i += 1) {
    if (pieces[i].length > 0) {
      tokens.push(pieces[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null) {
    return [0, false];
  }
  if (text.length === 0 || text.length > INT_TEXT_MAX) {
    return [0, false];
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    return [0, false];
  }
  if (index >= text.length) {
    return [0, false];
  }
  let value = 0;
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return [0, false];
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    index += 1;
  }
  return [sign * value, true];
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function parseWord(text, limit) {
  if (text === undefined || text.length === 0 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (!isDigit && !isUpper && !isLower && ch !== "_") {
      return false;
    }
  }
  return true;
}

function lookup(table, word) {
  for (let i = 0; i < table.length; i += 1) {
    if (table[i] === word) {
      return i;
    }
  }
  return -1;
}

function parseCount(tokens, least, most) {
  if (tokens.length < least || tokens.length > most) {
    return false;
  }
  return true;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  SURFACES, WEATHERS, TIRES, STATUS_NAMES,
  tokenize, parseInteger, inRange, parseWord, lookup, parseCount, clamp,
};
