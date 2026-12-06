"use strict";

const MAX_ID_LEN = 8;
const MAX_TILES = 100000;
const MAX_ENERGY = 1000;
const MAX_STEPS = 1000;
const MAX_REACH = 3;
const MAX_PRI = 5;
const MAX_ARMOR = 100;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const toks = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      toks.push(parts[i]);
    }
  }
  return toks;
}

function isInt(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return false;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (start >= tok.length) {
    return false;
  }
  let i = start;
  while (i < tok.length) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseInt10(tok) {
  let neg = false;
  let i = 0;
  if (tok[0] === "+") {
    i = 1;
  } else if (tok[0] === "-") {
    neg = true;
    i = 1;
  }
  let value = 0;
  while (i < tok.length) {
    value = value * 10 + (tok.charCodeAt(i) - 48);
    i += 1;
  }
  return neg ? -value : value;
}

function boundedInt(tok, lo, hi) {
  if (!isInt(tok)) {
    return null;
  }
  const value = parseInt10(tok);
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function validId(tok) {
  if (typeof tok !== "string" || tok.length === 0 || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const isDigit = code >= 48 && code <= 57;
    const isUpper = code >= 65 && code <= 90;
    const isLower = code >= 97 && code <= 122;
    if (!(isDigit || isUpper || isLower || code === 95)) {
      return false;
    }
  }
  return true;
}

function parseCmd(line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return null;
  }
  return { verb: toks[0].toUpperCase(), args: toks.slice(1) };
}

function argCount(args, expected) {
  return args.length === expected;
}

module.exports = {
  MAX_ID_LEN,
  MAX_TILES,
  MAX_ENERGY,
  MAX_STEPS,
  MAX_REACH,
  MAX_PRI,
  MAX_ARMOR,
  tokenize,
  isInt,
  parseInt10,
  boundedInt,
  validId,
  parseCmd,
  argCount,
};
