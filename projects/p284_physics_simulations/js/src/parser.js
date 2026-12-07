"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    throw new ParseError("SYNTAX");
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    throw new ParseError("SYNTAX");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new ParseError("RANGE");
  }
  if (value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function parseId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 32) {
    throw new ParseError("SYNTAX");
  }
  if (!/^[A-Za-z0-9_]+$/.test(text)) {
    throw new ParseError("SYNTAX");
  }
  return text;
}

function requireCount(tokens, expected) {
  if (tokens.length !== expected) {
    throw new ParseError("SYNTAX");
  }
}

function parseEnvArgs(tokens) {
  requireCount(tokens, 5);
  return {
    envId: parseId(tokens[0]),
    width: parseInteger(tokens[1], 1, 1000000),
    height: parseInteger(tokens[2], 1, 1000000),
    gravity: parseInteger(tokens[3], -1000, 1000),
    friction: parseInteger(tokens[4], 0, 10000)
  };
}

function parseBodyArgs(tokens, env) {
  requireCount(tokens, 7);
  return {
    bodyId: parseId(tokens[1]),
    mass: parseInteger(tokens[2], 1, 1000),
    x: parseInteger(tokens[3], 0, env.width),
    y: parseInteger(tokens[4], 0, env.height),
    vx: parseInteger(tokens[5], -100000, 100000),
    vy: parseInteger(tokens[6], -100000, 100000)
  };
}

module.exports = {
  ParseError,
  splitLine,
  parseInteger,
  parseId,
  requireCount,
  parseEnvArgs,
  parseBodyArgs
};
