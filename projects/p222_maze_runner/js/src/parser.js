"use strict";

const OPEN = 0;
const WALL = 1;
const STAR = 2;
const EXIT = 3;

const DIRS = {
  U: [-1, 0],
  D: [1, 0],
  L: [0, -1],
  R: [0, 1],
};

const CELL_TYPES = {
  open: OPEN,
  wall: WALL,
  star: STAR,
  exit: EXIT,
};

function splitLine(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseIntToken(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (value < -2000000000 || value > 2000000000) {
    return null;
  }
  return value;
}

function parsePair(tokens) {
  if (tokens.length !== 2) {
    return null;
  }
  const first = parseIntToken(tokens[0]);
  const second = parseIntToken(tokens[1]);
  if (first === null || second === null) {
    return null;
  }
  return [first, second];
}

function parseDir(token) {
  if (Object.prototype.hasOwnProperty.call(DIRS, token)) {
    return DIRS[token];
  }
  return null;
}

function parseCellType(token) {
  if (Object.prototype.hasOwnProperty.call(CELL_TYPES, token)) {
    return CELL_TYPES[token];
  }
  return null;
}

function hasNoArgs(tokens) {
  return tokens.length === 0;
}

module.exports = {
  OPEN,
  WALL,
  STAR,
  EXIT,
  DIRS,
  CELL_TYPES,
  splitLine,
  parseIntToken,
  parsePair,
  parseDir,
  parseCellType,
  hasNoArgs,
};
