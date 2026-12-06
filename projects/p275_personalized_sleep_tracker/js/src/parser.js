"use strict";

const UID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const NAME_CHARS = UID_CHARS + ".-";
const CHRONO_VALUES = { early: 0, neutral: 1, night: 2 };
const FIELD_VALUES = { bed: 1, wake: 2, quality: 3, caffeine: 4, exercise: 5, date: 6 };
const SORT_VALUES = { date: 0, dur: 1, quality: 2, score: 3 };
const ORDER_VALUES = { asc: 0, desc: 1 };
const INT_MIN = -100000;
const INT_MAX = 100000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (text === null || text === undefined || text === "") {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    if (text[0] === "-") {
      sign = -1;
    }
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  let index = start;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    index += 1;
  }
  const value = sign * parseInt(text.slice(start), 10);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < INT_MIN || value > INT_MAX) {
    return null;
  }
  return value;
}

function validChars(text, allowed, low, high) {
  if (text.length < low || text.length > high) {
    return false;
  }
  let index = 0;
  while (index < text.length) {
    if (allowed.indexOf(text[index]) < 0) {
      return false;
    }
    index += 1;
  }
  return true;
}

function parseUid(text) {
  if (!validChars(text, UID_CHARS, 1, 16)) {
    return null;
  }
  return text;
}

function parseName(text) {
  if (!validChars(text, NAME_CHARS, 1, 24)) {
    return null;
  }
  return text;
}

function parseDate(text) {
  if (text.length !== 10 || text[4] !== "-" || text[7] !== "-") {
    return null;
  }
  const year = parseInteger(text.slice(0, 4));
  const month = parseInteger(text.slice(5, 7));
  const day = parseInteger(text.slice(8, 10));
  if (year === null || month === null || day === null) {
    return null;
  }
  if (year < 1900 || year > 2100) {
    return null;
  }
  if (month < 1 || month > 12) {
    return null;
  }
  if (day < 1 || day > 31) {
    return null;
  }
  return text;
}

function lookup(table, text) {
  if (Object.prototype.hasOwnProperty.call(table, text)) {
    return table[text];
  }
  return null;
}

module.exports = {
  tokenize,
  parseInteger,
  parseUid,
  parseName,
  parseDate,
  parseChrono: (text) => lookup(CHRONO_VALUES, text),
  parseField: (text) => lookup(FIELD_VALUES, text),
  parseSort: (text) => lookup(SORT_VALUES, text),
  parseOrder: (text) => lookup(ORDER_VALUES, text),
};
