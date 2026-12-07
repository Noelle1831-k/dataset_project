"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (!token) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  return Number(token);
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function splitCommand(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  return { command: parts[0], args: parts.slice(1) };
}

function parseIntegers(tokens) {
  const values = [];
  for (const token of tokens) {
    const value = parseInteger(token);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

module.exports = { tokenize, parseInteger, inRange, splitCommand, parseIntegers };
