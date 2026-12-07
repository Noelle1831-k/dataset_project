"use strict";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isFinite(value)) {
    return null;
  }
  return Math.trunc(value);
}

function parseUint(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(text);
}

function validTitle(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  let index = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
    index += 1;
  }
  return true;
}

function validTaskArgs(parts) {
  if (!validId(parts[0])) {
    return false;
  }
  if (!validTitle(parts[1])) {
    return false;
  }
  const priority = parseUint(parts[2], 1, 5);
  const duration = parseUint(parts[3], 1, 1440);
  const deadline = parseUint(parts[4], 0, 100000);
  return priority !== null && duration !== null && deadline !== null;
}

function parseWindow(tokens) {
  if (tokens.length !== 3) {
    return null;
  }
  const start = parseUint(tokens[1], 0, 1440);
  const end = parseUint(tokens[2], 0, 1440);
  if (start === null || end === null || start >= end) {
    return null;
  }
  return { start: start, end: end };
}

module.exports = {
  tokenize: tokenize,
  parseInteger: parseInteger,
  parseUint: parseUint,
  validId: validId,
  validTitle: validTitle,
  validTaskArgs: validTaskArgs,
  parseWindow: parseWindow,
};
