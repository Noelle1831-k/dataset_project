'use strict';

function readCommand(raw) {
  const text = raw.trim();
  if (text.length === 0) {
    return null;
  }
  const pieces = text.split(/\s+/);
  return { command: pieces[0].toUpperCase(), fields: pieces.slice(1) };
}

function isIdentifier(text) {
  if (text.length < 1 || text.length > 12) {
    return false;
  }
  return /^[a-z][a-z0-9]{0,11}$/.test(text);
}

function parseInteger(text) {
  if (text.length === 0 || text.length > 18 || !/^[0-9]+$/.test(text)) {
    return null;
  }
  return parseInt(text, 10);
}

function boundedInteger(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function exactArity(fields, expected) {
  return fields.length === expected;
}

module.exports = { readCommand, isIdentifier, parseInteger, boundedInteger, exactArity };
