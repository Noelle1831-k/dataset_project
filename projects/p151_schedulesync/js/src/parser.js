"use strict";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return null;
  }
  return stripped.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseNonNeg(text) {
  return parseInteger(text, 0, 1000000000);
}

function parsePositive(text) {
  return parseInteger(text, 1, 1000000000);
}

function parsePriority(text) {
  return parseInteger(text, 1, 5);
}

function validWord(text, limit) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_.-]+$/.test(text);
}

function parseAdd(args) {
  if (args.length !== 5 && args.length !== 6) {
    return null;
  }
  const ident = parsePositive(args[0]);
  const title = args[1];
  const priority = parsePriority(args[2]);
  const start = parseInteger(args[3], 0, 10000);
  const duration = parseInteger(args[4], 1, 1440);
  const tag = args.length === 6 ? args[5] : "general";
  if (ident === null || priority === null || start === null || duration === null) {
    return null;
  }
  if (!validWord(title, 32) || !validWord(tag, 32)) {
    return null;
  }
  return { ident, title, priority, start, duration, tag };
}

function parseUpdate(args) {
  if (args.length !== 4) {
    return null;
  }
  const ident = parsePositive(args[0]);
  const priority = parsePriority(args[1]);
  const start = parseInteger(args[2], 0, 10000);
  const duration = parseInteger(args[3], 1, 1440);
  if (ident === null || priority === null || start === null || duration === null) {
    return null;
  }
  return { ident, priority, start, duration };
}

function parseWindow(args) {
  if (args.length !== 2) {
    return null;
  }
  const begin = parseNonNeg(args[0]);
  const end = parseNonNeg(args[1]);
  if (begin === null || end === null || begin > end) {
    return null;
  }
  return { begin, end };
}

module.exports = {
  tokenize,
  parseInteger,
  parseNonNeg,
  parsePositive,
  parsePriority,
  validWord,
  parseAdd,
  parseUpdate,
  parseWindow,
};
