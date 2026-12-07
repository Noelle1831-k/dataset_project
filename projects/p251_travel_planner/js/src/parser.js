"use strict";

const MODES = ["WALK", "BUS", "TRAIN", "FLY"];
const PREFS = ["FAST", "CHEAP", "BAL"];
const MAX_NAME = 12;
const MAX_DIGITS = 12;

function isAlnum(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
}

function splitLine(line) {
  const tokens = line.split(/\s+/);
  const cleaned = [];
  for (let i = 0; i < tokens.length; i += 1) {
    if (tokens[i].length > 0) {
      cleaned.push(tokens[i]);
    }
  }
  return cleaned;
}

function validName(token) {
  if (token.length === 0 || token.length > MAX_NAME) {
    return false;
  }
  if (!isAlnum(token[0])) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (isAlnum(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(token) {
  if (token.length === 0 || token.length > MAX_DIGITS) {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
    if (token.length === 1) {
      return null;
    }
  }
  for (let i = start; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(token);
}

function parseMode(token) {
  return MODES.indexOf(token) >= 0 ? token : null;
}

function parsePref(token) {
  return PREFS.indexOf(token) >= 0 ? token : null;
}

module.exports = {
  MODES, PREFS, MAX_NAME, MAX_DIGITS,
  splitLine, validName, parseInteger, parseMode, parsePref
};
