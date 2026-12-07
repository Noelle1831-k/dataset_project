"use strict";

const GAME_TYPES = ["ARENA", "RACE", "PUZZLE", "COOP"];
const STRATEGIES = ["AGGR", "BALA", "DEFE", "ADPT"];

function splitTokens(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(text, low, high) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  return parseIntStrict(text, 1, 1000000);
}

function parseName(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (!/^[A-Za-z0-9_]{1,24}$/.test(text)) {
    return null;
  }
  return text;
}

function truncDiv(num, den) {
  if (den <= 0) {
    return 0;
  }
  const sign = num < 0 ? -1 : 1;
  return sign * Math.floor(Math.abs(num) / den);
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  } else if (value > high) {
    return high;
  }
  return value;
}

function gameBase(gtype) {
  if (gtype === "ARENA") {
    return 500;
  } else if (gtype === "RACE") {
    return 450;
  } else if (gtype === "PUZZLE") {
    return 400;
  } else if (gtype === "COOP") {
    return 350;
  }
  return 0;
}

function strategyBonus(strategy) {
  if (strategy === "AGGR") {
    return 40;
  } else if (strategy === "BALA") {
    return 20;
  } else if (strategy === "DEFE") {
    return 10;
  } else if (strategy === "ADPT") {
    return 30;
  }
  return 0;
}

function isGameType(value) {
  return GAME_TYPES.indexOf(value) >= 0;
}

function isStrategy(value) {
  return STRATEGIES.indexOf(value) >= 0;
}

module.exports = {
  GAME_TYPES,
  STRATEGIES,
  splitTokens,
  parseIntStrict,
  parseId,
  parseName,
  truncDiv,
  clamp,
  gameBase,
  strategyBonus,
  isGameType,
  isStrategy,
};
