"use strict";

const BOARD_SIZE = 7;
const TILE_VALUES = { A: 1, B: 2, C: 3, D: 4, E: 5 };
const DIRS = [[1, 0], [-1, 0], [0, 1], [0, -1]];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parsePid(text) {
  if (text.length < 2 || text[0] !== "P") {
    return null;
  }
  const num = parseInteger(text.slice(1));
  if (num === null || num < 1) {
    return null;
  }
  return num;
}

function parseRange(text, lo, hi) {
  const num = parseInteger(text);
  if (num === null || num < lo || num > hi) {
    return null;
  }
  return num;
}

function parseCoordPair(rtext, ctext) {
  const r = parseRange(rtext, 0, BOARD_SIZE - 1);
  const c = parseRange(ctext, 0, BOARD_SIZE - 1);
  if (r === null || c === null) {
    return null;
  }
  return [r, c];
}

function parseCell(text) {
  const parts = text.split(",");
  if (parts.length !== 2) {
    return null;
  }
  return parseCoordPair(parts[0], parts[1]);
}

function parseTile(text) {
  if (!Object.prototype.hasOwnProperty.call(TILE_VALUES, text)) {
    return null;
  }
  return [text, TILE_VALUES[text]];
}

module.exports = {
  BOARD_SIZE,
  TILE_VALUES,
  DIRS,
  tokenize,
  parseInteger,
  parsePid,
  parseRange,
  parseCoordPair,
  parseCell,
  parseTile,
};
