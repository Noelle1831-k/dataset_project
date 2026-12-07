"use strict";

const MIN_DIM = 3;
const MAX_DIM = 12;
const MAX_MOVES = 999;
const MAX_LEVEL = 9;
const MAX_SEED = 99999;
const MAX_RANK = 100;

function splitLine(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInts(tokens, count) {
  if (tokens.length !== count + 1) {
    return null;
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const value = Number(tokens[i]);
    if (!Number.isInteger(value)) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function tokenError(tokens, count) {
  if (tokens.length !== count + 1) {
    return "ERR ARGS";
  }
  for (let i = 1; i < tokens.length; i += 1) {
    const value = Number(tokens[i]);
    if (!Number.isInteger(value)) {
      return "ERR NOT_INT";
    }
  }
  return null;
}

function validInit(rows, cols, moves, level, seed) {
  if (rows < MIN_DIM || rows > MAX_DIM) {
    return false;
  }
  if (cols < MIN_DIM || cols > MAX_DIM) {
    return false;
  }
  if (moves < 1 || moves > MAX_MOVES) {
    return false;
  }
  if (level < 1 || level > MAX_LEVEL) {
    return false;
  }
  if (seed < 0 || seed > MAX_SEED) {
    return false;
  }
  return true;
}

function validRank(k) {
  return k >= 1 && k <= MAX_RANK;
}

module.exports = {
  splitLine,
  parseInts,
  tokenError,
  validInit,
  validRank
};
