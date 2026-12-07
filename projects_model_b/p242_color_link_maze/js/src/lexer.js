"use strict";

const COLORS = ["RED", "BLUE", "GREEN", "YELLOW"];
const MAX_DIM = 64;
const MAX_ID = 9999;
const MAX_TOP = 64;

function tokenize(line) {
  const text = line.trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function lexInt(token, lo, hi) {
  if (!token || token.length > 11) return undefined;
  if (!/^-?[0-9]+$/.test(token)) return undefined;
  if (token.replace("-", "").length > 10) return undefined;
  const value = parseInt(token, 10);
  if (!Number.isFinite(value) || value < lo || value > hi) return undefined;
  return value;
}

function lexPos(token) {
  return lexInt(token, 0, MAX_DIM - 1);
}

function lexId(token) {
  return lexInt(token, 1, MAX_ID);
}

function commandOf(tokens) {
  return tokens.length > 0 ? tokens[0].toUpperCase() : "";
}

module.exports = { COLORS, MAX_DIM, MAX_ID, MAX_TOP, tokenize, lexInt, lexPos, lexId, commandOf };
