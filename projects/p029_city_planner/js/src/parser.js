"use strict";

const TYPE_NAMES = ["RES", "COM", "IND", "PARK", "ROAD"];
const TYPE_CODES = { RES: 0, COM: 1, IND: 2, PARK: 3, ROAD: 4 };
const COST = [1000, 1500, 2000, 500, 100];
const UPKEEP = [10, 12, 15, 5, 2];
const MAX_LEVEL = 5;
const MAX_DIM = 80;
const MAX_BUILDINGS = 1024;
const MAX_BUDGET = 5000000;
const INT_MAX = 2147483647;

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let sign = 1;
  let pos = 0;
  if (text[0] === "-") {
    sign = -1;
    pos = 1;
  } else if (text[0] === "+") {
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
    if (sign > 0 && value > INT_MAX) {
      return null;
    }
    if (sign < 0 && value > INT_MAX) {
      return null;
    }
    pos = pos + 1;
  }
  return sign * value;
}

function parseType(text) {
  if (Object.prototype.hasOwnProperty.call(TYPE_CODES, text)) {
    return TYPE_CODES[text];
  }
  return -1;
}

function typeName(code) {
  if (code < 0 || code >= TYPE_NAMES.length) {
    return "NONE";
  }
  return TYPE_NAMES[code];
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function formatErr(code) {
  return "ERR " + code;
}

function joinFields(parts) {
  const text = [];
  for (let i = 0; i < parts.length; i += 1) {
    text.push(String(parts[i]));
  }
  return text.join(" ");
}

module.exports = {
  TYPE_NAMES, TYPE_CODES, COST, UPKEEP, MAX_LEVEL, MAX_DIM, MAX_BUILDINGS,
  MAX_BUDGET, INT_MAX, tokenize, parseIntStrict, parseType, typeName,
  inRange, formatErr, joinFields,
};
