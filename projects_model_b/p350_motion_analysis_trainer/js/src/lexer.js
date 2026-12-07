"use strict";

const DIGITS = "0123456789";
const NAME_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const WORD_PATTERN = /^[A-Za-z]+$/;
const INT_PATTERN = /^[+-]?\d+$/;
const MAX_TOKENS = 6;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  // Collapse any run of whitespace and drop the surrounding padding.
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function decodeInt(text, low, high) {
  // Strict base-10 decoding keeps Python, JS, C++ and C in lock step.
  if (typeof text !== "string" || !INT_PATTERN.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function decodeName(text, limit) {
  const cap = limit === undefined ? 16 : limit;
  const pattern = cap === 16 ? NAME_PATTERN : new RegExp("^[A-Za-z0-9_-]{1," + cap + "}$");
  if (typeof text !== "string" || !pattern.test(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function decodeWord(text) {
  if (typeof text !== "string" || !WORD_PATTERN.test(text)) {
    throw new LexError("ARG");
  }
  return text.toUpperCase();
}

function requireArity(args, expected) {
  if (!Array.isArray(args) || args.length !== expected) {
    throw new LexError("SYNTAX");
  }
  return args;
}

function characterIsDigit(ch) {
  return DIGITS.indexOf(ch) >= 0;
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { command: "", args: [] };
  }
  if (tokens.length > MAX_TOKENS) {
    throw new LexError("SYNTAX");
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = { LexError, splitTokens, decodeInt, decodeName, decodeWord, requireArity, characterIsDigit, parseLine };
