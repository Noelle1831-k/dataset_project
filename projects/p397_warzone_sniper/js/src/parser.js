"use strict";

const VALID_ID = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -2147483647 || value > 2147483647) {
    return null;
  }
  return value;
}

function validIdentifier(text) {
  return text.length >= 1 && text.length <= 16 && VALID_ID.test(text);
}

function within(value, low, high) {
  return value >= low && value <= high;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = { tokenize, parseInteger, validIdentifier, within, parseCommand };
