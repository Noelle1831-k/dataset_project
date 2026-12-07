"use strict";

const MAX_ID_LEN = 16;
const INT_LIMIT = 2147483647;
const ACTIONS = ["ATTACK", "EVADE", "SCAVENGE", "REST"];

class ParseError extends Error {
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

function parseInteger(token) {
  if (token === undefined || token.length === 0) {
    throw new ParseError("ARG");
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start >= token.length) {
    throw new ParseError("ARG");
  }
  for (let i = start; i < token.length; i += 1) {
    const ch = token.charCodeAt(i);
    if (ch < 48 || ch > 57) {
      throw new ParseError("ARG");
    }
  }
  const value = Number(token);
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    throw new ParseError("ARG");
  }
  return value;
}

function parseZone(token) {
  const zone = parseInteger(token);
  if (zone < 0 || zone > 23) {
    throw new ParseError("ZONE");
  }
  return zone;
}

function parseAction(token) {
  const action = token.toUpperCase();
  for (let i = 0; i < ACTIONS.length; i += 1) {
    if (ACTIONS[i] === action) {
      return action;
    }
  }
  throw new ParseError("ACT");
}

function isValidId(token) {
  if (token === undefined || token.length === 0 || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const low = ch.toLowerCase();
    const letter = low >= "a" && low <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function parseId(token) {
  if (!isValidId(token)) {
    throw new ParseError("ARG");
  }
  return token;
}

function requireTokens(tokens, count, code) {
  const limit = code === undefined ? "ARG" : code;
  if (tokens.length !== count) {
    throw new ParseError(limit);
  }
  return tokens;
}

function parseCommand(tokens) {
  return tokens[0].toUpperCase();
}

module.exports = {
  MAX_ID_LEN,
  INT_LIMIT,
  ACTIONS,
  ParseError,
  tokenize,
  parseInteger,
  parseZone,
  parseAction,
  parseId,
  requireTokens,
  parseCommand,
};
