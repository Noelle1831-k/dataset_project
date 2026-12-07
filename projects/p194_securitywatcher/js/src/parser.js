"use strict";

const ID_MAX = 16;
const NAME_MAX = 32;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  return { cmd: parts[0].toUpperCase(), args: parts.slice(1) };
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > ID_MAX) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function validKind(token) {
  return token === "process" || token === "file" || token === "log";
}

function validName(token) {
  if (token === undefined || token === null) {
    return false;
  }
  return token.length >= 1 && token.length <= NAME_MAX;
}

function parseIntStrict(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  if (!/^-?[0-9]+$/.test(token)) {
    return null;
  }
  return Number(token);
}

function parseBounded(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = { tokenize, validId, validKind, validName, parseIntStrict, parseBounded };
