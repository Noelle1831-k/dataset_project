"use strict";

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseIntStrict(token) {
  if (typeof token !== "string" || !/^-?[0-9]+$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function isValidId(token) {
  return /^[A-Za-z0-9]{1,8}$/.test(token);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = { tokenize, parseIntStrict, isValidId, inRange };
