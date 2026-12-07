"use strict";

const MODES = ["WALK", "BIKE", "BUS", "RAIL"];
const MAX_VALUE = 1000000000;
const MAX_STOP_LEN = 15;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseUint(text) {
  if (!isDigits(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value > MAX_VALUE) {
    return null;
  }
  return value;
}

function parseMode(text) {
  for (let code = 0; code < MODES.length; code += 1) {
    if (text === MODES[code]) {
      return code;
    }
  }
  return null;
}

function modeName(code) {
  if (code >= 0 && code < MODES.length) {
    return MODES[code];
  }
  return "?";
}

function validStopChar(ch) {
  return (
    (ch >= "a" && ch <= "z") ||
    (ch >= "A" && ch <= "Z") ||
    (ch >= "0" && ch <= "9") ||
    ch === "_" ||
    ch === "-"
  );
}

function parseStop(text) {
  if (text.length === 0 || text.length > MAX_STOP_LEN) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!validStopChar(text[i])) {
      return null;
    }
  }
  return text;
}

module.exports = {
  MODES,
  MAX_VALUE,
  MAX_STOP_LEN,
  tokenize,
  isDigits,
  parseUint,
  parseMode,
  modeName,
  parseStop,
};
