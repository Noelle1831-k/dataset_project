"use strict";

const VALID_CLASSES = ["stock", "rally", "formula"];
const VALID_FEATS = ["nitro", "drift", "slipstream"];

function tokenize(line) {
  const parts = line.split(/[ \t\r\n]+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  return Number(text);
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [null, []];
  }
  return [tokens[0].toUpperCase(), tokens.slice(1)];
}

function validId(text) {
  return /^[A-Za-z0-9_]{1,12}$/.test(text);
}

function validClass(text) {
  return VALID_CLASSES.indexOf(text) >= 0;
}

function validFeat(text) {
  return VALID_FEATS.indexOf(text) >= 0;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function networkError(code) {
  return "ERR " + code;
}

module.exports = {
  VALID_CLASSES,
  VALID_FEATS,
  tokenize,
  parseInteger,
  parseCommand,
  validId,
  validClass,
  validFeat,
  inRange,
  networkError
};
