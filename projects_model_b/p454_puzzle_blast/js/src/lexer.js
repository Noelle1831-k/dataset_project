"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) return [];
  return stripped.split(/\s+/).map((part) => part.toUpperCase());
}

function decodeInt(text) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    throw new ParseError("ERR ARGS");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    throw new ParseError("ERR ARGS");
  }
  return value;
}

function requireRange(value, low, high) {
  if (value < low || value > high) {
    throw new ParseError("ERR BOUNDS");
  }
  return value;
}

function parseExact(tokens, count, low, high) {
  if (tokens.length !== count + 1) {
    throw new ParseError("ERR ARGS");
  }
  const values = tokens.slice(1).map(decodeInt);
  for (const value of values) requireRange(value, low, high);
  return values;
}

function parseQueryArgs(tokens) {
  if (tokens.length < 2) throw new ParseError("ERR ARGS");
  const mode = tokens[1];
  if (mode === "FILTER" && tokens.length === 3) {
    return { mode, color: decodeInt(tokens[2]) };
  }
  if (mode === "CELL" && tokens.length === 4) {
    return { mode, x: decodeInt(tokens[2]), y: decodeInt(tokens[3]) };
  }
  if (mode === "RANK" && tokens.length === 3) {
    return { mode, limit: decodeInt(tokens[2]) };
  }
  throw new ParseError("ERR ARGS");
}

module.exports = { ParseError, tokenize, decodeInt, requireRange, parseExact, parseQueryArgs };
