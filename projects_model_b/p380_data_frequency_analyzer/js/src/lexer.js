"use strict";

const VALUE_MIN = -1000000000;
const VALUE_MAX = 1000000000;
const ROLLBACK_MAX = 1000;
const TOP_K_MIN = 1;
const TOP_K_MAX = 64;

const ID_PATTERN = /^[a-z0-9_-]{1,16}$/;
const LABEL_PATTERN = /^[A-Za-z0-9_.:-]{1,24}$/;
const INT_PATTERN = /^-?[0-9]{1,10}$/;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function decodeInt(token) {
  if (typeof token !== "string" || !INT_PATTERN.test(token)) {
    return undefined;
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < VALUE_MIN || value > VALUE_MAX) {
    return undefined;
  }
  return value;
}

function decodeIn(token, low, high) {
  const value = decodeInt(token);
  if (value === undefined || value < low || value > high) {
    return undefined;
  }
  return value;
}

function isId(token) {
  return typeof token === "string" && ID_PATTERN.test(token);
}

function isLabel(token) {
  return typeof token === "string" && LABEL_PATTERN.test(token);
}

module.exports = {
  VALUE_MIN,
  VALUE_MAX,
  ROLLBACK_MAX,
  TOP_K_MIN,
  TOP_K_MAX,
  tokenize,
  decodeInt,
  decodeIn,
  isId,
  isLabel,
};
