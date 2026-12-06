"use strict";
// Token scanning and strict integer validation for the ShopSearch protocol.

const MAX_PRICE = 100000000;
const MAX_STOCK = 1000000;
const MAX_RATING = 10000;
const MAX_STARS = 5;

function splitTokens(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return { value: 0, ok: false };
  }
  let index = 0;
  if (text[0] === "-") {
    index = 1;
    if (text.length === 1) {
      return { value: 0, ok: false };
    }
  }
  let value = 0;
  for (let pos = index; pos < text.length; pos += 1) {
    const code = text.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return { value: 0, ok: false };
    }
    value = value * 10 + (code - 48);
    if (value > 2147483648) {
      return { value: 0, ok: false };
    }
  }
  if (index === 1) {
    value = -value;
  }
  if (value < -2147483648 || value > 2147483647) {
    return { value: 0, ok: false };
  }
  return { value, ok: true };
}

function parseBounded(text, low, high) {
  const parsed = parseInteger(text);
  if (!parsed.ok) {
    return { value: 0, error: "ERR PARSE" };
  }
  if (parsed.value < low || parsed.value > high) {
    return { value: 0, error: "ERR RANGE" };
  }
  return { value: parsed.value, error: null };
}

function parseStars(text) {
  const parsed = parseInteger(text);
  if (!parsed.ok) {
    return { value: 0, error: "ERR PARSE" };
  }
  if (parsed.value < 1 || parsed.value > MAX_STARS) {
    return { value: 0, error: "ERR RANGE" };
  }
  return { value: parsed.value, error: null };
}

function requireArity(tokens, count) {
  if (tokens.length !== count) {
    return false;
  }
  for (let i = 0; i < tokens.length; i += 1) {
    if (tokens[i] === "") {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_PRICE,
  MAX_STOCK,
  MAX_RATING,
  MAX_STARS,
  splitTokens,
  parseInteger,
  parseBounded,
  parseStars,
  requireArity,
};
