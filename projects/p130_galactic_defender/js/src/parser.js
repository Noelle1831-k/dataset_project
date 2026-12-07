"use strict";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token === "+" || token === "-") {
    return null;
  }
  let sign = 1;
  let index = 0;
  if (token[0] === "-" || token[0] === "+") {
    sign = token[0] === "-" ? -1 : 1;
    index = 1;
    if (index === token.length) {
      return null;
    }
  }
  let value = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function parseBounded(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function normalizeCommand(token) {
  if (token === undefined || token === null) {
    return null;
  }
  return token.toUpperCase();
}

function commandName(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  return normalizeCommand(tokens[0]);
}

function commandArgs(tokens) {
  return tokens.slice(1);
}

module.exports = {
  tokenize,
  parseIntStrict,
  parseBounded,
  normalizeCommand,
  commandName,
  commandArgs,
};
