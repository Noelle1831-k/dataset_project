'use strict';

const MAX_INT = 1000000000;
const ID_MAX_LEN = 16;
const DIGITS = /^-?\d+$/;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const raw = trimmed.split(/\s+/);
  const tokens = [];
  for (let index = 0; index < raw.length; index += 1) {
    if (raw[index].length > 0) {
      tokens.push(raw[index]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  if (!DIGITS.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (value < -MAX_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return { value: null, code: 'BAD_INT' };
  }
  if (value < low || value > high) {
    return { value: null, code: 'BAD_RANGE' };
  }
  return { value, code: null };
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0 || text.length > ID_MAX_LEN) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const digit = ch >= '0' && ch <= '9';
    const lower = ch >= 'a' && ch <= 'z';
    const upper = ch >= 'A' && ch <= 'Z';
    if (!digit && !lower && !upper && ch !== '_') {
      return false;
    }
  }
  return true;
}

function parseId(text) {
  if (!validId(text)) {
    return { value: null, code: 'BAD_ID' };
  }
  return { value: text, code: null };
}

module.exports = {
  MAX_INT,
  ID_MAX_LEN,
  splitLine,
  parseInteger,
  parseBounded,
  validId,
  parseId,
};
