"use strict";

const MAX_ABS = 1000000000;

const ERR = {
  ARGS: "ERR ARGS",
  RANGE: "ERR RANGE",
  SKU: "ERR SKU",
  STATE: "ERR STATE",
  CASH: "ERR CASH",
  CAPACITY: "ERR CAPACITY",
  NOENT: "ERR NOENT",
  UNDO: "ERR UNDO",
  CMD: "ERR CMD",
};

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let value = 0;
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    index += 1;
  }
  return sign * value;
}

function intArg(tokens, index) {
  const value = parseInteger(tokens[index]);
  if (value === null || Math.abs(value) > MAX_ABS) {
    return null;
  }
  return value;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

function validSku(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 12) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

module.exports = { MAX_ABS, ERR, tokenize, parseInteger, intArg, arity, validSku };
