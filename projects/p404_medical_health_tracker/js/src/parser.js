"use strict";

function isInt(token) {
  return typeof token === "string" && /^[+-]?\d+$/.test(token);
}

function parseInteger(token) {
  if (!isInt(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function isLeap(year) {
  return year % 4 === 0 && (year % 100 !== 0 || year % 400 === 0);
}

function daysInMonth(year, month) {
  const table = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  if (month === 2 && isLeap(year)) {
    return 29;
  }
  return table[month - 1];
}

function parseDate(token) {
  const value = parseInteger(token);
  if (value === null || value < 19000101 || value > 29991231) {
    return null;
  }
  const year = Math.floor(value / 10000);
  const month = Math.floor(value / 100) % 100;
  const day = value % 100;
  if (month < 1 || month > 12 || day < 1) {
    return null;
  }
  if (day > daysInMonth(year, month)) {
    return null;
  }
  return value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function fieldName(token) {
  if (token === "steps" || token === "sleep" ||
      token === "calories" || token === "stress") {
    return token;
  }
  return null;
}

module.exports = {
  isInt, parseInteger, parseDate, parseBounded,
  splitLine, fieldName, daysInMonth
};
