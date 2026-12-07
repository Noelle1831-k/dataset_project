"use strict";

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseIntToken(token, low, high) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "-" || token[0] === "+") {
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    if (token[i] < "0" || token[i] > "9") {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value === 0 ? 0 : value;
}

function validId(token) {
  if (token === undefined || token === null || token.length === 0 || token.length > 32) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

function commandOf(tokens) {
  return tokens.length === 0 ? "" : tokens[0];
}

module.exports = { splitLine, parseIntToken, validId, arity, commandOf };
