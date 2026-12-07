"use strict";

const INT_MIN = -1000000;
const INT_MAX = 1000000000;

function splitLine(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((token) => token.length > 0);
}

function parseInteger(text) {
  if (typeof text !== "string") {
    return null;
  }
  if (text.length === 0 || text.length > 12) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let digits = 0;
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    digits += 1;
    index += 1;
  }
  if (digits === 0) {
    return null;
  }
  const signed = sign * value;
  if (signed < INT_MIN || signed > INT_MAX) {
    return null;
  }
  return signed;
}

function parseDomain(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return [null, "ERR SYNTAX"];
  }
  if (value < low || value > high) {
    return [null, "ERR RANGE"];
  }
  return [value, null];
}

function isWord(text, limit = 32) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (alpha || digit || text[index] === "_" || text[index] === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseStatus(text) {
  const word = text.toUpperCase();
  if (word === "ALL" || word === "OPEN" || word === "ACTIVE" || word === "DONE") {
    return word;
  }
  return null;
}

module.exports = { splitLine, parseInteger, parseDomain, isWord, parseStatus };
