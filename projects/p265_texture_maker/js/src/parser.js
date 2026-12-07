"use strict";

const KNOWN_COMMANDS = [
  "NEW", "SET", "RECT", "NOISE", "BLEND", "UNDO", "STAT", "RANK", "STATS",
];

const VALUE_MIN = 0;
const VALUE_MAX = 255;
const MAX_DIM = 64;

function isBlank(line) {
  return line.trim().length === 0;
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function toInt(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (tok[0] === "-" || tok[0] === "+") {
    if (tok[0] === "-") {
      sign = -1;
    }
    index = 1;
    if (index >= tok.length) {
      return null;
    }
  }
  let digits = 0;
  let value = 0;
  while (index < tok.length) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    digits += 1;
    index += 1;
    if (value > 1000000000) {
      return null;
    }
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function intArg(args, position) {
  if (position >= args.length) {
    return null;
  }
  return toInt(args[position]);
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function validValue(value) {
  return inRange(value, VALUE_MIN, VALUE_MAX);
}

function validCoord(value, limit) {
  return inRange(value, 0, limit - 1);
}

function validDim(value) {
  return inRange(value, 1, MAX_DIM);
}

function isKnown(token) {
  return KNOWN_COMMANDS.indexOf(token) >= 0;
}

module.exports = {
  KNOWN_COMMANDS, MAX_DIM, isBlank, tokenize, toInt, intArg, inRange,
  validValue, validCoord, validDim, isKnown,
};
