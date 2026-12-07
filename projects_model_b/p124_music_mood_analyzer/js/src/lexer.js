"use strict";

const INT_LIMIT_DIGITS = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function decodeIntText(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > INT_LIMIT_DIGITS + 1) {
    return null;
  }
  let start = 0;
  let negative = false;
  if (text[0] === "-") {
    negative = true;
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const magnitude = Number(text.slice(start));
  return negative ? -magnitude : magnitude;
}

function toPairs(tokens) {
  const pairs = Object.create(null);
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq < 0) {
      return null;
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (key.length === 0 || value.length === 0 || key in pairs) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function rejectUnknown(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return false;
    }
  }
  return true;
}

function readInt(pairs, name, lo, hi, required) {
  if (!(name in pairs)) {
    return { ok: !required, value: 0, present: false };
  }
  const value = decodeIntText(pairs[name]);
  if (value === null || value < lo || value > hi) {
    return { ok: false, value: 0, present: true };
  }
  return { ok: true, value, present: true };
}

function readToken(pairs, name, allowed, required) {
  if (!(name in pairs)) {
    return { ok: !required, value: "", present: false };
  }
  const value = pairs[name];
  if (!allowed.includes(value)) {
    return { ok: false, value: "", present: true };
  }
  return { ok: true, value, present: true };
}

function validateId(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > 24) {
    return false;
  }
  for (const ch of value) {
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!digit && !lower && !upper && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { verb: "", tokens: [] };
  }
  return { verb: tokens[0].toUpperCase(), tokens: tokens.slice(1) };
}

module.exports = {
  tokenize,
  decodeIntText,
  toPairs,
  rejectUnknown,
  readInt,
  readToken,
  validateId,
  parseCommand,
};
