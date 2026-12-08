"use strict";

const STYLE_BONUS = {
  dots: 12,
  stripes: 25,
  grid: 18,
  waves: 30,
  chevron: 22,
};
const SHAPE_KINDS = ["circle", "square", "triangle", "star"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function decodeId(token) {
  if (typeof token !== "string" || !/^[a-z][a-z0-9_]{0,11}$/.test(token)) {
    return null;
  }
  return token;
}

function decodeStyle(token) {
  if (typeof token !== "string" || !(token in STYLE_BONUS)) {
    return null;
  }
  return token;
}

function decodeShape(token) {
  if (typeof token !== "string" || !SHAPE_KINDS.includes(token)) {
    return null;
  }
  return token;
}

function decodeColor(token) {
  if (typeof token !== "string" || !/^[0-9a-fA-F]{6}$/.test(token)) {
    return null;
  }
  return token.toUpperCase();
}

function parseNumber(token, low, high) {
  if (typeof token !== "string" || !/^[0-9]+$/.test(token)) {
    return { value: null, code: "BAD_INT" };
  }
  const value = parseInt(token, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    return { value: null, code: "RANGE" };
  }
  return { value, code: null };
}

module.exports = {
  STYLE_BONUS,
  SHAPE_KINDS,
  tokenize,
  decodeId,
  decodeStyle,
  decodeShape,
  decodeColor,
  parseNumber,
};
