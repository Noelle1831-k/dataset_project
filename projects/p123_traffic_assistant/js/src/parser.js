"use strict";

const MAX_ID_LEN = 20;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (!token || token.length === 0) {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  let value = 0;
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function validId(token) {
  if (!token || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    if (!ID_CHARS.includes(token[index])) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = splitLine(line);
  if (tokens === null) {
    return null;
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function exactArgs(args, count) {
  return args.length === count;
}

module.exports = {
  MAX_ID_LEN,
  splitLine,
  parseInteger,
  validId,
  parseCommand,
  exactArgs,
};
