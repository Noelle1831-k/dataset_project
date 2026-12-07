"use strict";

// Line tokenizer and strict scalar decoders shared by every command.
const ID_MAX = 16;
const DIGITS_MAX = 18;
const INTEGER_PATTERN = /^-?\d{1,18}$/;
const ID_PATTERN = /^[A-Za-z0-9_]{1,16}$/;
const FILTER_KINDS = ["BLUR", "SHARPEN", "POSTERIZE", "GRAIN", "EDGE"];

function splitLine(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function commandName(token) {
  return token ? token.toUpperCase() : "";
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || !INTEGER_PATTERN.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function resolveId(token) {
  if (typeof token !== "string" || token.length > ID_MAX || !ID_PATTERN.test(token)) {
    return null;
  }
  return token.toLowerCase();
}

function resolveKind(token) {
  if (typeof token !== "string") {
    return null;
  }
  const upper = token.toUpperCase();
  return FILTER_KINDS.indexOf(upper) >= 0 ? upper : null;
}

module.exports = {
  ID_MAX,
  DIGITS_MAX,
  FILTER_KINDS,
  splitLine,
  commandName,
  parseInteger,
  resolveId,
  resolveKind,
};
