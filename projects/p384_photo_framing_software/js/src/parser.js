"use strict";

const STYLES = ["artistic", "classic", "modern"];
const EFFECTS = ["glow", "none", "shadow", "vignette"];
const SORTS = ["area", "border", "id", "x", "y"];

function tokenize(line) {
  const trimmed = line.replace(/[\r\n\t]/g, " ");
  const parts = trimmed.split(" ");
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    return { value: 0, ok: false };
  }
  const start = text[0] === "+" || text[0] === "-" ? 1 : 0;
  if (text.length === start) {
    return { value: 0, ok: false };
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { value: 0, ok: false };
    }
  }
  const value = parseInt(text, 10);
  if (value < -1000000000 || value > 1000000000) {
    return { value: 0, ok: false };
  }
  return { value, ok: true };
}

function parseUnsigned(text) {
  const res = parseInteger(text);
  if (!res.ok || res.value < 0) {
    return { value: 0, ok: false };
  }
  return res;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function isName(text, limit) {
  if (text === undefined || text.length === 0 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 97 || code > 122) {
      return false;
    }
  }
  return true;
}

function inSet(text, allowed) {
  for (let i = 0; i < allowed.length; i += 1) {
    if (allowed[i] === text) {
      return true;
    }
  }
  return false;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  STYLES,
  EFFECTS,
  SORTS,
  tokenize,
  parseInteger,
  parseUnsigned,
  inRange,
  isName,
  inSet,
  arity,
};
