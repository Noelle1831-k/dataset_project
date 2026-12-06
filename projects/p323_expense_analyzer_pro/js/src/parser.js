"use strict";

// Tokenizing, bounded integer parsing and calendar helpers.

const AMOUNT_LIMIT = 1000000000;
const ID_LIMIT = 24;
const CAT_LIMIT = 16;
const DATE_MIN_YEAR = 2000;
const DATE_MAX_YEAR = 2100;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/[ \t\r\n]+/);
}

function asciiDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseAmount(text) {
  if (!asciiDigits(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (value > AMOUNT_LIMIT) {
    return null;
  }
  return value;
}

function parseId(text) {
  if (text.length === 0 || text.length > ID_LIMIT) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit && code !== 95) {
      return null;
    }
  }
  return text;
}

function parseCategory(text) {
  if (text.length === 0 || text.length > CAT_LIMIT) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 97 || code > 122) {
      return null;
    }
  }
  return text;
}

function leapYear(year) {
  if (year % 400 === 0) {
    return true;
  }
  if (year % 100 === 0) {
    return false;
  }
  return year % 4 === 0;
}

function daysInMonth(year, month) {
  const lengths = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  if (month === 2 && leapYear(year)) {
    return 29;
  }
  return lengths[month - 1];
}

function parseDate(text) {
  if (text.length !== 8 || !asciiDigits(text)) {
    return null;
  }
  const year = parseInt(text.slice(0, 4), 10);
  const month = parseInt(text.slice(4, 6), 10);
  const day = parseInt(text.slice(6, 8), 10);
  if (year < DATE_MIN_YEAR || year > DATE_MAX_YEAR) {
    return null;
  }
  if (month < 1 || month > 12) {
    return null;
  }
  if (day < 1 || day > daysInMonth(year, month)) {
    return null;
  }
  return year * 10000 + month * 100 + day;
}

function parseCount(text, low, high) {
  if (!asciiDigits(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = {
  AMOUNT_LIMIT,
  tokenize,
  asciiDigits,
  parseAmount,
  parseId,
  parseCategory,
  leapYear,
  daysInMonth,
  parseDate,
  parseCount,
};
