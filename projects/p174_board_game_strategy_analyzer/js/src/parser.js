"use strict";

function tokenize(line) {
  const text = String(line).trim();
  if (text.length === 0) {
    return [];
  }
  const parts = text.split(/\s+/);
  return parts.filter((tok) => tok.length > 0);
}

function parseIntStrict(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const text = String(tok);
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function validName(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  const text = String(tok);
  if (text.length === 0 || text.length > 48) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function upperCommand(tok) {
  if (tok === undefined || tok === null) {
    return "";
  }
  return String(tok).toUpperCase();
}

function parseArgs(line, expected) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  const cmd = upperCommand(parts[0]);
  const argv = parts.slice(1);
  if (argv.length !== expected) {
    return null;
  }
  return { cmd, argv };
}

module.exports = { tokenize, parseIntStrict, inRange, validName, upperCommand, parseArgs };
