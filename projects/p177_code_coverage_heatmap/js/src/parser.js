"use strict";

const NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./:-";
const INT_CHARS = "0123456789";
const MAX_INT = 1000000000;

function splitTokens(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function isIntToken(token) {
  if (token.length === 0 || token.length > 10) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (INT_CHARS.indexOf(token[i]) < 0) {
      return false;
    }
  }
  return true;
}

function toInt(token) {
  let value = 0;
  for (let i = 0; i < token.length; i += 1) {
    value = value * 10 + (token.charCodeAt(i) - 48);
    if (value > MAX_INT) {
      return -1;
    }
  }
  return value;
}

function validName(token) {
  if (token.length === 0 || token.length > 64) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (NAME_CHARS.indexOf(token[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { command: "", args: [] };
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  return { command: command, args: args };
}

function expectArgs(args, low, high) {
  return args.length >= low && args.length <= high;
}

module.exports = {
  splitTokens,
  isIntToken,
  toInt,
  validName,
  parseCommand,
  expectArgs
};
