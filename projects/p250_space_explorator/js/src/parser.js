"use strict";

const VALID_TYPES = ["planet", "moon", "dwarf", "asteroid", "comet"];
const VALID_FIELDS = ["name", "type", "dist", "radius", "moons"];
const RANK_FIELDS = ["score", "dist", "radius", "moons"];

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let sign = 1;
  let index = 0;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let value = 0;
  let digits = 0;
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    digits += 1;
    index += 1;
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function isValidId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  const first = text[0];
  if (first < "a" || first > "z") {
    return false;
  }
  for (let i = 1; i < text.length; i += 1) {
    const ch = text[i];
    const alpha = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function isValidName(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!upper && !lower && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function isValidType(text) {
  return VALID_TYPES.includes(text);
}

function isValidField(text) {
  return VALID_FIELDS.includes(text);
}

module.exports = {
  VALID_TYPES,
  VALID_FIELDS,
  RANK_FIELDS,
  splitTokens,
  parseInteger,
  parseRange,
  isValidId,
  isValidName,
  isValidType,
  isValidField,
};
