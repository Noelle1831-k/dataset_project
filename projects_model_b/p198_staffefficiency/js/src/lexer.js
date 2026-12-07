"use strict";

const COMMANDS = ["HIRE", "ASSIGN", "FEEDBACK", "TRAIN", "ROLLBACK", "FILTER", "REPORT"];
const EXITS = ["EXIT", "QUIT"];

function splitLine(line) {
  const text = String(line).trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  return tokens[0].toUpperCase();
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  for (const char of body) {
    if (char < "0" || char > "9") {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 16) {
    return false;
  }
  for (const char of token) {
    const lower = char >= "a" && char <= "z";
    const digit = char >= "0" && char <= "9";
    if (!lower && !digit && char !== "_") {
      return false;
    }
  }
  return token[0] >= "a" && token[0] <= "z";
}

function parseKeyValues(tokens, allowed) {
  const result = {};
  for (const token of tokens) {
    if (token.split("=").length !== 2) {
      return null;
    }
    const parts = token.split("=");
    const key = parts[0];
    const value = parts[1];
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(result, key) || !value) {
      return null;
    }
    result[key] = value;
  }
  return result;
}

module.exports = { COMMANDS, EXITS, splitLine, commandOf, parseInteger, validId, parseKeyValues };
