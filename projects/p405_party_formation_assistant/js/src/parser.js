"use strict";

const CLASSES = ["tank", "healer", "dps", "mage", "rogue", "support"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/[ \t]+/);
}

function isDigit(code) {
  return code >= 48 && code <= 57;
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  } else if (text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (!isDigit(code)) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (!Number.isSafeInteger(value)) {
      return null;
    }
  }
  return sign * value;
}

function validClass(cls) {
  return CLASSES.indexOf(cls) >= 0;
}

function validName(name) {
  if (name.length < 1 || name.length > 16) {
    return false;
  }
  for (let i = 0; i < name.length; i += 1) {
    const code = name.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    if (alpha || isDigit(code) || code === 95 || code === 45) {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseAdd(tokens) {
  if (tokens.length !== 6) {
    return null;
  }
  const id = parseInteger(tokens[1]);
  const power = parseInteger(tokens[4]);
  const synergy = parseInteger(tokens[5]);
  if (!inRange(id, 1, 9999)) {
    return null;
  }
  if (!validName(tokens[2])) {
    return null;
  }
  if (!inRange(power, 0, 999) || !inRange(synergy, 0, 999)) {
    return null;
  }
  return { id, name: tokens[2], cls: tokens[3], power, synergy };
}

function parseSet(tokens) {
  if (tokens.length !== 4) {
    return null;
  }
  const id = parseInteger(tokens[1]);
  const power = parseInteger(tokens[2]);
  const synergy = parseInteger(tokens[3]);
  if (!inRange(id, 1, 9999)) {
    return null;
  }
  if (!inRange(power, 0, 999) || !inRange(synergy, 0, 999)) {
    return null;
  }
  return { id, power, synergy };
}

function parseMaxsize(tokens) {
  if (tokens.length !== 2) {
    return null;
  }
  return parseInteger(tokens[1]);
}

function parseTop(tokens) {
  if (tokens.length !== 2) {
    return null;
  }
  return parseInteger(tokens[1]);
}

module.exports = {
  CLASSES,
  tokenize,
  parseInteger,
  validClass,
  validName,
  inRange,
  parseAdd,
  parseSet,
  parseMaxsize,
  parseTop
};
