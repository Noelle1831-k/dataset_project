"use strict";
// Line tokenization and strict scalar decoding for the colony protocol.

const COMMANDS = [
  "FOUND", "BUILD", "ADVANCE", "DEMOLISH", "STATUS", "RANK", "UNDO", "EXIT", "QUIT",
];
const MIN_TICKS = 1;
const MAX_TICKS = 100;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function upper(token) {
  return token.toUpperCase();
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validIdent(token) {
  return typeof token === "string" && /^[a-z][a-z0-9_]{0,30}$/.test(token);
}

module.exports = {
  COMMANDS,
  MIN_TICKS,
  MAX_TICKS,
  tokenize,
  upper,
  parseInteger,
  validIdent,
};
