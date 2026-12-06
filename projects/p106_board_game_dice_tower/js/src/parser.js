"use strict";

const MIN_SIDES = 2;
const MAX_SIDES = 100;
const MAX_DICE = 20;
const MAX_LEVELS = 10;
const MAX_SEED = 1000000000;

function tokenize(line) {
  const parts = line.trim().split(" ");
  const tokens = [];
  for (const part of parts) {
    if (part !== "") {
      tokens.push(part);
    }
  }
  return tokens;
}

function parseInteger(token) {
  let text = token.trim();
  if (text === "") {
    return null;
  }
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    text = text.slice(1);
  } else if (text[0] === "+") {
    text = text.slice(1);
  }
  if (text === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 2000000000) {
      return null;
    }
  }
  return sign * value;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function parseArgs(tokens, wanted) {
  if (tokens.length !== wanted + 1) {
    return null;
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const number = parseInteger(tokens[i]);
    if (number === null) {
      return null;
    }
    values.push(number);
  }
  return values;
}

function configError(sides, dice, levels) {
  if (!inRange(sides, MIN_SIDES, MAX_SIDES)) {
    return "BAD_RANGE";
  }
  if (!inRange(dice, 1, MAX_DICE)) {
    return "BAD_RANGE";
  }
  if (!inRange(levels, 0, MAX_LEVELS)) {
    return "BAD_RANGE";
  }
  return null;
}

module.exports = {
  MIN_SIDES,
  MAX_SIDES,
  MAX_DICE,
  MAX_LEVELS,
  MAX_SEED,
  tokenize,
  parseInteger,
  inRange,
  parseArgs,
  configError,
};
