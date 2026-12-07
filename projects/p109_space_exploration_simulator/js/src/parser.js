"use strict";

// Tokenizer and strict numeric parsers shared by every command module.

const CLASS_NAMES = ["SCOUT", "CRUISER", "HAULER", "DREADNOUGHT"];

function tokenize(line) {
  const clean = line.replace(/\t/g, " ").replace(/\r/g, " ").trim();
  if (clean === "") {
    return [];
  }
  return clean.split(" ").filter((part) => part !== "");
}

function upper(token) {
  let result = "";
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch >= "a" && ch <= "z") {
      result += String.fromCharCode(ch.charCodeAt(0) - 32);
    } else {
      result += ch;
    }
  }
  return result;
}

function parseStrictInt(token, low, high) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let digits = token;
  let negative = false;
  if (digits[0] === "-") {
    negative = true;
    digits = digits.slice(1);
  } else if (digits[0] === "+") {
    digits = digits.slice(1);
  }
  if (digits === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < digits.length; i += 1) {
    const code = digits.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 100000000) {
      return null;
    }
  }
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function classIndex(token) {
  const name = upper(token);
  for (let i = 0; i < CLASS_NAMES.length; i += 1) {
    if (CLASS_NAMES[i] === name) {
      return i;
    }
  }
  return -1;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = { CLASS_NAMES, tokenize, upper, parseStrictInt, classIndex, arity };
