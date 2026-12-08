"use strict";

const DIRECTIONS = ["horizontal", "vertical", "diagonal", "radial"];

class LexFailure extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (!/^[0-9]+$/.test(text)) {
    throw new LexFailure("BAD_INT");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexFailure("RANGE");
  }
  return value;
}

function parseId(text) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(text)) {
    throw new LexFailure("BAD_ID");
  }
  return text;
}

function parseColor(text) {
  if (!/^#[0-9A-Fa-f]{6}$/.test(text)) {
    throw new LexFailure("BAD_COLOR");
  }
  return "#" + text.slice(1).toUpperCase();
}

function parseDirection(text) {
  if (!DIRECTIONS.includes(text)) {
    throw new LexFailure("BAD_DIRECTION");
  }
  return text;
}

function parsePair(text) {
  const first = text.indexOf("=");
  if (first <= 0 || first === text.length - 1 ||
      text.indexOf("=", first + 1) !== -1) {
    throw new LexFailure("BAD_ARG");
  }
  return [text.slice(0, first), text.slice(first + 1)];
}

module.exports = {
  DIRECTIONS,
  LexFailure,
  tokenize,
  parseInteger,
  parseId,
  parseColor,
  parseDirection,
  parsePair,
};
