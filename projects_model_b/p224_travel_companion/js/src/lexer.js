"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isValidKey(key) {
  if (key.length === 0) {
    return false;
  }
  for (let i = 0; i < key.length; i += 1) {
    const ch = key[i];
    const lower = ch >= "a" && ch <= "z";
    if (!lower && ch !== "_") {
      return false;
    }
  }
  return true;
}

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const chunks = text.split(/[\s]+/);
  const verb = chunks[0].toUpperCase();
  const fields = {};
  for (let i = 1; i < chunks.length; i += 1) {
    const chunk = chunks[i];
    const eq = chunk.indexOf("=");
    if (eq <= 0) {
      throw new LexError("SYNTAX");
    }
    const key = chunk.slice(0, eq);
    const value = chunk.slice(eq + 1);
    if (!isValidKey(key) || value.indexOf("=") >= 0) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("DUP_KEY");
    }
    fields[key] = value;
  }
  return { verb, fields };
}

function toInt(text) {
  if (text.length === 0) {
    throw new LexError("BAD_INT");
  }
  const sign = text[0] === "-" || text[0] === "+" ? text[0] : "";
  const body = sign === "" ? text : text.slice(1);
  if (body.length === 0) {
    throw new LexError("BAD_INT");
  }
  for (let i = 0; i < body.length; i += 1) {
    if (body[i] < "0" || body[i] > "9") {
      throw new LexError("BAD_INT");
    }
  }
  const value = parseInt(body, 10);
  return sign === "-" ? -value : value;
}

function takeInt(fields, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) {
      throw new LexError("MISSING_" + key.toUpperCase());
    }
    return fallback;
  }
  return toInt(fields[key]);
}

function checkWord(text) {
  if (text.length === 0) {
    throw new LexError("BAD_WORD");
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== ":" && ch !== "-") {
      throw new LexError("BAD_WORD");
    }
  }
  return text;
}

function takeWord(fields, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) {
      throw new LexError("MISSING_" + key.toUpperCase());
    }
    return fallback;
  }
  return checkWord(fields[key]);
}

function takeEnum(fields, key, allowed, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) {
      throw new LexError("MISSING_" + key.toUpperCase());
    }
    return fallback;
  }
  const token = fields[key].toUpperCase();
  if (!allowed.includes(token)) {
    throw new LexError("BAD_ENUM");
  }
  return token;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  LexError,
  splitLine,
  toInt,
  takeInt,
  takeWord,
  checkWord,
  takeEnum,
  clamp,
  isValidKey,
};
