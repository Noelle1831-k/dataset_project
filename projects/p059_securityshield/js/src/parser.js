"use strict";

const CLASSES = ["cam", "sensor", "gateway", "hub", "lock"];
const VERDICTS = ["ALLOW", "DENY", "BLOCK"];
const MAX_IDENT = 31;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((t) => t.length > 0);
}

function isIdent(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > MAX_IDENT) {
    return false;
  }
  let i = 0;
  while (i < tok.length) {
    const ch = tok[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    const ok = lower || upper || digit || ch === "_" || ch === "-" || ch === ".";
    if (!ok) {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseInteger(tok, lo, hi) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > 12) {
    return null;
  }
  let i = 0;
  if (tok[0] === "-") {
    if (tok.length === 1) {
      return null;
    }
    i = 1;
  }
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    i += 1;
  }
  const value = Number(tok);
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function isClass(tok) {
  return CLASSES.indexOf(tok) >= 0;
}

function isVerdict(tok) {
  return VERDICTS.indexOf(tok) >= 0;
}

function classBase(tok) {
  let base = 0;
  if (tok === "cam") {
    base = 40;
  } else if (tok === "sensor") {
    base = 20;
  } else if (tok === "gateway") {
    base = 60;
  } else if (tok === "hub") {
    base = 30;
  } else if (tok === "lock") {
    base = 50;
  }
  return base;
}

function argCount(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  CLASSES,
  VERDICTS,
  MAX_IDENT,
  tokenize,
  isIdent,
  parseInteger,
  isClass,
  isVerdict,
  classBase,
  argCount,
};
