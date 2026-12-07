"use strict";

const MAX_CASH = 1000000000000;
const MAX_PRICE = 1000000000;
const MAX_STOCK = 10000;
const MAX_DAYS = 365;
const MAX_HISTORY = 1000;

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isWord(text) {
  if (text === undefined || text.length === 0 || text.length > 32) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!(upper || lower || digit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function parseInteger(token, low, high) {
  if (token === undefined || token.length === 0) {
    return { value: 0, err: "ERR_INT" };
  }
  let start = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    sign = token[0] === "-" ? -1 : 1;
    start = 1;
  }
  if (start === token.length) {
    return { value: 0, err: "ERR_INT" };
  }
  const digits = token.slice(start);
  if (digits.length > 15) {
    return { value: 0, err: "ERR_RANGE" };
  }
  let value = 0;
  for (let i = 0; i < digits.length; i += 1) {
    const code = digits.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { value: 0, err: "ERR_INT" };
    }
    value = value * 10 + (code - 48);
  }
  value *= sign;
  if (value < low || value > high) {
    return { value: 0, err: "ERR_RANGE" };
  }
  return { value, err: "" };
}

function asError(code) {
  if (code.startsWith("ERR ")) {
    return code;
  }
  if (code.startsWith("ERR_")) {
    return "ERR " + code.slice(4);
  }
  return code;
}

module.exports = {
  MAX_CASH,
  MAX_PRICE,
  MAX_STOCK,
  MAX_DAYS,
  MAX_HISTORY,
  splitLine,
  isWord,
  parseInteger,
  asError,
};
