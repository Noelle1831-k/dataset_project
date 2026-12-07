"use strict";

const MIN_INT = -1000000000;
const MAX_INT = 1000000000;
const MAX_TASKS = 256;
const MAX_HISTORY = 4096;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < MIN_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function validId(value) {
  return value !== null && value >= 1 && value <= 1000000;
}

function validMode(mode) {
  if (typeof mode !== "string") {
    return false;
  }
  const lowered = mode.toLowerCase();
  return lowered === "all" || lowered === "open" || lowered === "done";
}

function parseRange(tokens) {
  if (tokens.length === 2) {
    return [0, MAX_INT];
  }
  if (tokens.length !== 4) {
    return null;
  }
  const low = parseInteger(tokens[2]);
  const high = parseInteger(tokens[3]);
  if (low === null || high === null) {
    return null;
  }
  if (low < 0 || high < low || high > MAX_INT) {
    return null;
  }
  return [low, high];
}

module.exports = {
  MIN_INT,
  MAX_INT,
  MAX_TASKS,
  MAX_HISTORY,
  tokenize,
  parseInteger,
  validId,
  validMode,
  parseRange,
};
