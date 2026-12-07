"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function parseCommand(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseInts(args, expected) {
  if (args.length !== expected) {
    return null;
  }
  const values = [];
  for (let index = 0; index < args.length; index += 1) {
    const value = parseInteger(args[index]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseBest(args) {
  if (args.length === 0) {
    return 3;
  }
  if (args.length !== 1) {
    return null;
  }
  const count = parseInteger(args[0]);
  return inRange(count, 1, 10) ? count : null;
}

module.exports = {
  tokenize,
  parseInteger,
  parseCommand,
  parseInts,
  inRange,
  parseBest,
};
