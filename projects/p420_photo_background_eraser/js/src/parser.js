"use strict";

const MAX_DIM = 64;
const MAX_CELLS = 4096;
const MAX_UNDO = 128;
const MAX_TOP = 64;
const INT_LIMIT = 1000000000;

const COMMANDS = ["INIT", "SET", "RECT", "FLOOD", "CROP", "UNDO", "QUERY", "QUIT"];
const FIXED_ARITY = { INIT: 2, SET: 3, RECT: 5, FLOOD: 3, CROP: 4, UNDO: 0, QUIT: 0 };

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let pos = 0;
  let sign = 1;
  const head = token.charAt(0);
  if (head === "-" || head === "+") {
    if (head === "-") {
      sign = -1;
    }
    pos = 1;
  }
  if (pos >= token.length) {
    return null;
  }
  let value = 0;
  while (pos < token.length) {
    const code = token.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    pos += 1;
  }
  return sign * value;
}

function inRange(value, low, high) {
  if (value < low) {
    return false;
  }
  return value <= high;
}

function capacityOk(width, height) {
  if (!inRange(width, 1, MAX_DIM)) {
    return false;
  }
  if (!inRange(height, 1, MAX_DIM)) {
    return false;
  }
  return width * height <= MAX_CELLS;
}

function errorReply(code) {
  return { kind: "err", code: code };
}

function parseLine(line) {
  const text = line.trim();
  if (text === "" || text.startsWith("#")) {
    return { kind: "skip" };
  }
  const tokens = text.split(/\s+/);
  const name = tokens[0].toUpperCase();
  if (COMMANDS.indexOf(name) < 0) {
    return errorReply("UNKNOWN_CMD");
  }
  const args = tokens.slice(1);
  if (name === "QUIT") {
    if (args.length !== 0) {
      return errorReply("BAD_ARGS");
    }
    return { kind: "quit" };
  }
  if (name === "QUERY") {
    if (args.length < 1 || args.length > 2) {
      return errorReply("BAD_ARGS");
    }
    return { kind: "call", cmd: name, nums: args };
  }
  if (args.length !== FIXED_ARITY[name]) {
    return errorReply("BAD_ARGS");
  }
  const nums = [];
  for (const token of args) {
    const value = parseInteger(token);
    if (value === null) {
      return errorReply("BAD_ARGS");
    }
    nums.push(value);
  }
  return { kind: "call", cmd: name, nums: nums };
}

module.exports = {
  MAX_DIM,
  MAX_CELLS,
  MAX_UNDO,
  MAX_TOP,
  INT_LIMIT,
  inRange,
  capacityOk,
  parseInteger,
  parseLine,
};
