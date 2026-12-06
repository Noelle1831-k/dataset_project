"use strict";

const UNIT_NAMES = ["infantry", "archer", "cavalry", "siege"];
const BUILD_NAMES = ["farm", "barracks", "market", "quarry", "wall"];
const INT_LIMIT = 2000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (!text) {
    return null;
  }
  let index = 0;
  let sign = 1;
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
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function indexOfName(names, name) {
  for (let index = 0; index < names.length; index += 1) {
    if (names[index] === name) {
      return index;
    }
  }
  return -1;
}

function unitIndex(name) {
  return indexOfName(UNIT_NAMES, name);
}

function buildingIndex(name) {
  return indexOfName(BUILD_NAMES, name);
}

function isQuit(tokens) {
  return tokens.length === 1 && tokens[0] === "QUIT";
}

module.exports = {
  UNIT_NAMES,
  BUILD_NAMES,
  tokenize,
  parseIntStrict,
  unitIndex,
  buildingIndex,
  isQuit,
};
