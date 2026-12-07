"use strict";

const ID_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;
const FIELD_NAMES = ["modules", "loc", "complexity", "team"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseNonneg(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  const value = parseNonneg(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function validId(token) {
  return typeof token === "string" && ID_PATTERN.test(token);
}

function fieldIndex(name) {
  let index = 0;
  while (index < FIELD_NAMES.length) {
    if (FIELD_NAMES[index] === name) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function fieldBounds(index) {
  if (index === 0) {
    return [0, 10000];
  }
  if (index === 1) {
    return [0, 100000000];
  }
  if (index === 2) {
    return [1, 100];
  }
  if (index === 3) {
    return [1, 256];
  }
  return [-1, -1];
}

module.exports = {
  tokenize,
  parseNonneg,
  parsePositive,
  validId,
  fieldIndex,
  inRange,
  fieldBounds,
};
