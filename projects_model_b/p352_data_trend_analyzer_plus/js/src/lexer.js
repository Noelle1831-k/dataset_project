// Line tokenizer, duplicate detection, and integer decoders.
const domain = require("./domain");

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) {
    return null;
  }
  const command = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const splitAt = token.indexOf("=");
    if (splitAt <= 0 || splitAt === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, splitAt).toLowerCase();
    const value = token.slice(splitAt + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireArgs(args, allowed, required) {
  const allowedSet = new Set(allowed);
  const keys = Object.keys(args);
  for (let index = 0; index < keys.length; index += 1) {
    if (!allowedSet.has(keys[index])) {
      throw new LexError("ARG");
    }
  }
  for (let index = 0; index < required.length; index += 1) {
    if (!Object.prototype.hasOwnProperty.call(args, required[index])) {
      throw new LexError("ARG");
    }
  }
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseValue(text) {
  return parseInteger(text, domain.VALUE_MIN, domain.VALUE_MAX);
}

function parseHorizon(text) {
  return parseInteger(text, 1, domain.HORIZON_MAX);
}

function parseTop(text) {
  return parseInteger(text, 1, domain.TOP_MAX);
}

function parseSteps(text) {
  return parseInteger(text, 1, 4096);
}

module.exports = {
  LexError, parseLine, requireArgs, parseInteger,
  parseValue, parseHorizon, parseTop, parseSteps
};
