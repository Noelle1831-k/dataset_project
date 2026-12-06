"use strict";

const TERRAINS = ["plains", "hills", "forest", "capital"];
const MAX_ID = 1000000;
const MAX_AMOUNT = 1000000;
const MAX_TOKEN = 32;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isIdent(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95)) {
      return false;
    }
  }
  return true;
}

function parseBounded(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  } else if (text[0] === "+") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  let value = 0;
  for (let pos = start; pos < text.length; pos += 1) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > MAX_AMOUNT + 1) {
      return null;
    }
  }
  value = sign * value;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isTerrain(text) {
  return TERRAINS.indexOf(text) >= 0;
}

function parsePositive(text) {
  return parseBounded(text, 1, MAX_ID);
}

function parseAmount(text) {
  return parseBounded(text, 0, MAX_AMOUNT);
}

module.exports = {
  TERRAINS,
  MAX_ID,
  MAX_AMOUNT,
  MAX_TOKEN,
  tokenize,
  isIdent,
  parseBounded,
  isTerrain,
  parsePositive,
  parseAmount,
};
