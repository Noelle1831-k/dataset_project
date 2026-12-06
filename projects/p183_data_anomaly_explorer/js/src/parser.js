"use strict";

const MAX_ID_LEN = 16;
const MAX_METRIC_LEN = 16;
const VALUE_LIMIT = 1000000;
const MAX_BP = 1000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAsciiAlnum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return ch >= "0" && ch <= "9";
}

function validIdent(token, limit) {
  if (typeof token !== "string" || token.length === 0 || token.length > limit) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (isAsciiAlnum(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const start = token[0] === "+" || token[0] === "-" ? 1 : 0;
  if (start >= token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const sign = token[0] === "-" ? -1 : 1;
  return sign * Number(token.slice(start));
}

function inValueRange(value) {
  return value >= -VALUE_LIMIT && value <= VALUE_LIMIT;
}

function truncDiv(num, den) {
  if (den <= 0) {
    return 0;
  }
  const negative = num < 0;
  const magnitude = negative ? -num : num;
  const rest = magnitude % den;
  const quotient = (magnitude - rest) / den;
  return negative ? -quotient : quotient;
}

function parseCount(token) {
  const value = parseInteger(token);
  if (value === null || value < 1 || value > 1000) {
    return null;
  }
  return value;
}

function parseBp(token) {
  const value = parseInteger(token);
  if (value === null || value < 0 || value > MAX_BP) {
    return null;
  }
  return value;
}

function validMetric(token) {
  if (token === "*") {
    return true;
  }
  return validIdent(token, MAX_METRIC_LEN);
}

module.exports = {
  MAX_ID_LEN,
  MAX_METRIC_LEN,
  VALUE_LIMIT,
  MAX_BP,
  tokenize,
  isAsciiAlnum,
  validIdent,
  parseInteger,
  inValueRange,
  truncDiv,
  parseCount,
  parseBp,
  validMetric,
};
