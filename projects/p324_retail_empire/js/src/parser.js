"use strict";

const ALLOWED_COMMANDS = [
  "INIT", "ADD", "PRICE", "BUY", "MARKET",
  "STEP", "UNDO", "RANK", "STATS", "QUIT"
];

const MAX_MONEY = 1000000000;
const MAX_PRICE = 10000000;
const MAX_UNITS = 1000000;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseInteger(token, low, high, code) {
  let text = token.trim();
  if (text.length === 0) {
    throw new ParseError(code);
  }
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    text = text.slice(1);
  } else if (text[0] === "+") {
    text = text.slice(1);
  }
  if (text.length === 0) {
    throw new ParseError("ERR INT");
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      throw new ParseError("ERR INT");
    }
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
  }
  value = sign * value;
  if (value < low || value > high) {
    throw new ParseError(code);
  }
  return value;
}

function parseWord(token, maxLength) {
  const text = token.trim();
  if (text.length === 0 || text.length > maxLength) {
    throw new ParseError("ERR ARGS");
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch === " " || ch === "\t" || ch === "|" || ch === ",") {
      throw new ParseError("ERR ARGS");
    }
  }
  return text;
}

function expectArgs(tokens, count) {
  if (tokens.length !== count) {
    throw new ParseError("ERR ARGS");
  }
}

function parseCommand(tokens) {
  const verb = tokens[0].toUpperCase();
  if (ALLOWED_COMMANDS.indexOf(verb) < 0) {
    throw new ParseError("ERR UNKNOWN");
  }
  return { verb, args: tokens.slice(1) };
}

module.exports = {
  ALLOWED_COMMANDS, MAX_MONEY, MAX_PRICE, MAX_UNITS, ParseError,
  tokenize, parseInteger, parseWord, expectArgs, parseCommand
};
