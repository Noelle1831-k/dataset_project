"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(raw) {
  const text = raw.trim();
  return text ? text.split(/\s+/) : [];
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    throw new LexError("SYNTAX");
  }
  let index = text[0] === "-" ? 1 : 0;
  if (index === text.length) {
    throw new LexError("SYNTAX");
  }
  while (index < text.length) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      throw new LexError("SYNTAX");
    }
    index += 1;
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseKv(tokens, allowed, required) {
  const values = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(values, key) ||
        !allowed.includes(key)) {
      throw new LexError("SYNTAX");
    }
    values[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      throw new LexError("SYNTAX");
    }
  }
  return values;
}

function intField(values, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(values, key)) {
    if (fallback === undefined) {
      throw new LexError("SYNTAX");
    }
    return fallback;
  }
  const number = parseInteger(values[key]);
  if (low !== undefined && number < low) {
    throw new LexError("RANGE");
  }
  if (high !== undefined && number > high) {
    throw new LexError("RANGE");
  }
  return number;
}

function validId(text) {
  if (!text || text.length > 20) {
    return false;
  }
  for (const ch of text) {
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function requireId(text) {
  if (!validId(text)) {
    throw new LexError("SYNTAX");
  }
  return text;
}

module.exports = {
  LexError, tokenize, parseInteger, parseKv, intField, validId, requireId,
};
