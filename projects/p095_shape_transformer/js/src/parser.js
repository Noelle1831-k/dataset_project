"use strict";

const MAX_INT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -MAX_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function validId(text) {
  if (!text || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!(digit || upper || lower || ch === "_")) {
      return false;
    }
  }
  return true;
}

function validKind(text) {
  return text === "rect" || text === "circle" || text === "tri";
}

function validOp(text) {
  return text === "MOVE" || text === "SCALE" || text === "ROTATE" || text === "SKEW";
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = {
  MAX_INT,
  tokenize,
  parseInteger,
  validId,
  validKind,
  validOp,
  inRange,
};
