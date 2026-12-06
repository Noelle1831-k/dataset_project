"use strict";

const MAX_FEATURES = 8;
const MAX_CLASSES = 8;
const MAX_ID_LEN = 32;
const MAX_FEATURE_VALUE = 10000;

function validId(text) {
  if (!text || text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const letter = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
    const digit = ch >= "0" && ch <= "9";
    if (!(letter || digit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < -1000000000 || value > 1000000000) {
    return null;
  }
  return value;
}

function parseFeature(text) {
  const value = parseInteger(text);
  if (value === null || value < -MAX_FEATURE_VALUE || value > MAX_FEATURE_VALUE) {
    return null;
  }
  return value;
}

function splitCommand(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

module.exports = { validId, parseInteger, parseFeature, splitCommand };
