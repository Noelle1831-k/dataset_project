"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const COMMANDS = new Set(["INIT", "SPAWN", "MOVE", "FIRE", "STEP", "ROLLBACK", "REPORT"]);

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseIntBounded(pairs, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    throw new LexError("ARG");
  }
  const text = pairs[key];
  if (!/^-?\d+$/.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseText(pairs, key, allowed) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    throw new LexError("ARG");
  }
  const value = pairs[key].toUpperCase();
  if (!allowed.includes(value)) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    throw new LexError("EMPTY");
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      throw new LexError("SYNTAX");
    }
    return { command, args: {} };
  }
  if (!COMMANDS.has(command)) {
    throw new LexError("CMD");
  }
  return { command, args: parsePairs(tokens.slice(1)) };
}

module.exports = { LexError, tokenize, parsePairs, parseIntBounded, parseText, decodeLine };
