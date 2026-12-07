"use strict";

const MAX_RESOURCE = 1000000000;
const MAX_COUNT = 1000;
const MAX_GARRISON = 1000000;
const MAX_TICKS = 1000;

const DIGITS = "0123456789";
const NAME_CHARS =
  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  const toks = [];
  for (const part of parts) {
    if (part !== "") {
      toks.push(part);
    }
  }
  return toks;
}

function parseIntToken(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (tok[0] === "-") {
    sign = -1;
    start = 1;
  } else if (tok[0] === "+") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    if (DIGITS.indexOf(tok[i]) < 0) {
      return null;
    }
  }
  const value = parseInt(tok.slice(start), 10);
  return sign * value;
}

function parseBounded(tok, low, high) {
  const value = parseIntToken(tok);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseName(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > 16) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (NAME_CHARS.indexOf(tok[i]) < 0) {
      return null;
    }
  }
  return tok;
}

function arity(toks, expected) {
  return toks.length === expected;
}

module.exports = {
  MAX_RESOURCE,
  MAX_COUNT,
  MAX_GARRISON,
  MAX_TICKS,
  tokenize,
  parseIntToken,
  parseBounded,
  parseName,
  arity,
};
