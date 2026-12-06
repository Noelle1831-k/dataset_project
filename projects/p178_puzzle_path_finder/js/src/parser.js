"use strict";

const MIN_DIM = 1;
const MAX_DIM = 40;
const LIMIT = 2147483647;
const DIRECTIONS = ["U", "D", "L", "R"];

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < -LIMIT || value > LIMIT) {
    return null;
  }
  return value;
}

function parseDirection(token) {
  if (typeof token === "string" && token.length === 1) {
    for (const direction of DIRECTIONS) {
      if (token === direction) {
        return direction;
      }
    }
  }
  return null;
}

function inBounds(width, height, x, y) {
  if (!Number.isInteger(x) || !Number.isInteger(y)) {
    return false;
  }
  return x >= MIN_DIM && x <= width && y >= MIN_DIM && y <= height;
}

function rotateDirection(direction) {
  const mapping = { U: "R", R: "D", D: "L", L: "U" };
  return mapping[direction];
}

module.exports = {
  MIN_DIM,
  MAX_DIM,
  splitTokens,
  parseInteger,
  parseDirection,
  inBounds,
  rotateDirection
};
