"use strict";

const NAME_MAX = 31;
const FAMILY_MAX = 15;
const WEAK_MAX = 15;

const FIELD_NAMES = ["name", "family", "tier", "hp", "atk", "def", "reward", "weakness"];
const SORT_MODES = ["threat", "reward", "tier", "name", "id"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(token) {
  if (token.length === 0 || token.length > 6) {
    return null;
  }
  let total = 0;
  let index = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
    index += 1;
  }
  return total;
}

function isWord(token, limit) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > limit) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    const underscore = code === 95;
    if (!digit && !upper && !lower && !underscore) {
      return false;
    }
  }
  return true;
}

function isField(name) {
  return FIELD_NAMES.indexOf(name) >= 0;
}

function fieldBounds(field) {
  if (field === "tier") {
    return [1, 10];
  }
  if (field === "hp") {
    return [1, 99999];
  }
  if (field === "atk" || field === "def" || field === "reward") {
    return [0, 9999];
  }
  return [0, 0];
}

function fieldWordLimit(field) {
  if (field === "name") {
    return NAME_MAX;
  }
  if (field === "family") {
    return FAMILY_MAX;
  }
  if (field === "weakness") {
    return WEAK_MAX;
  }
  return 0;
}

function isSortMode(mode) {
  return SORT_MODES.indexOf(mode) >= 0;
}

module.exports = {
  NAME_MAX: NAME_MAX,
  FAMILY_MAX: FAMILY_MAX,
  WEAK_MAX: WEAK_MAX,
  FIELD_NAMES: FIELD_NAMES,
  SORT_MODES: SORT_MODES,
  tokenize: tokenize,
  parseUint: parseUint,
  isWord: isWord,
  isField: isField,
  fieldBounds: fieldBounds,
  fieldWordLimit: fieldWordLimit,
  isSortMode: isSortMode,
};
