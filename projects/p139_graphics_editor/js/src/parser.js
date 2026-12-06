"use strict";

const MAX_DIM = 4096;
const MAX_ID = 16;
const MAX_TOKEN = 12;

function tokenize(line) {
  let cut = line.indexOf("#");
  if (cut >= 0) {
    line = line.slice(0, cut);
  }
  line = line.trim();
  if (line.length === 0) {
    return [];
  }
  return line.split(/\s+/);
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validId(tok) {
  if (tok === undefined || tok.length === 0 || tok.length > MAX_ID) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!(isAlpha(ch) || isDigit(ch) || ch === "_")) {
      return false;
    }
  }
  return true;
}

function validToken(tok) {
  if (tok === undefined || tok.length === 0 || tok === "-" || tok.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch === "#" || ch === " " || ch === "\t") {
      return false;
    }
  }
  return true;
}

function parseInteger(tok) {
  if (tok === undefined || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    if (tok.length === 1) {
      return null;
    }
    start = 1;
  }
  for (let i = start; i < tok.length; i += 1) {
    if (!isDigit(tok[i])) {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isFinite(value)) {
    return null;
  }
  return value;
}

function parseRange(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function splitRow(parts, count) {
  if (parts.length !== count + 1) {
    return { ok: false, args: [] };
  }
  return { ok: true, args: parts.slice(1) };
}

module.exports = {
  MAX_DIM,
  MAX_ID,
  MAX_TOKEN,
  tokenize,
  isAlpha,
  isDigit,
  validId,
  validToken,
  parseInteger,
  parseRange,
  splitRow,
};
