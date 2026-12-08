"use strict";

const STRATEGIES = ["AGGRO", "BALANCED", "DEFENSIVE"];
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const GAME_PATTERN = /^[A-Z0-9]{2,8}$/;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function isIdentifier(text) {
  return typeof text === "string" && ID_PATTERN.test(text);
}

function isGameCode(text) {
  return typeof text === "string" && GAME_PATTERN.test(text);
}

function isStrategy(text) {
  return STRATEGIES.indexOf(text) >= 0;
}

function parseNumber(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function checkedNumber(text, low, high) {
  const value = parseNumber(text);
  if (value === null) {
    return { value: null, error: "ARG" };
  }
  if (value < low || value > high) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

function commandShape(tokens) {
  if (tokens.length === 0) {
    return false;
  }
  const name = tokens[0];
  if (name === "EXIT" || name === "QUIT") {
    return tokens.length === 1;
  }
  if (name === "REGISTER") return tokens.length === 5;
  if (name === "RECORD") return tokens.length === 4;
  if (name === "PREDICT") return tokens.length === 3;
  if (name === "INSPECT" || name === "STATS" || name === "ROLLBACK") {
    return tokens.length === 2;
  }
  if (name === "LEADERBOARD") {
    return tokens.length === 2 || tokens.length === 3;
  }
  return false;
}

module.exports = {
  STRATEGIES,
  tokenize,
  isIdentifier,
  isGameCode,
  isStrategy,
  parseNumber,
  checkedNumber,
  commandShape
};
