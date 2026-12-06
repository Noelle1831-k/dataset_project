"use strict";

const MAX_ID_LEN = 16;
const MAX_DIGITS = 15;
const DIGITS = "0123456789";
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const GEN_RULES = ["LIN", "ALT", "GEO", "FIB"];
const OPS = ["SUM", "PRODX", "MAXGAP", "CNTEVEN"];
const FILTERS = ["ALL", "SOLVED", "UNSOLVED", "LIN", "ALT", "GEO", "FIB"];

function isSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\n" || ch === "\r" || ch === "\v" || ch === "\f";
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  const parts = [];
  let index = 0;
  while (index < text.length) {
    while (index < text.length && isSpace(text[index])) {
      index += 1;
    }
    if (index >= text.length) {
      break;
    }
    let start = index;
    while (index < text.length && !isSpace(text[index])) {
      index += 1;
    }
    parts.push(text.slice(start, index));
  }
  return parts;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (tok[0] === "+" || tok[0] === "-") {
    sign = tok[0] === "-" ? -1 : 1;
    body = tok.slice(1);
  }
  if (body.length === 0 || body.length > MAX_DIGITS) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (DIGITS.indexOf(body[i]) < 0) {
      return null;
    }
  }
  return sign * Number(body);
}

function parseIdentifier(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > MAX_ID_LEN) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (ID_CHARS.indexOf(tok[i]) < 0) {
      return null;
    }
  }
  return tok.toUpperCase();
}

function parseRule(tok, allowed) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const probe = tok.toUpperCase();
  for (let i = 0; i < allowed.length; i += 1) {
    if (probe === allowed[i]) {
      return allowed[i];
    }
  }
  return null;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  MAX_ID_LEN,
  MAX_DIGITS,
  GEN_RULES,
  OPS,
  FILTERS,
  tokenize,
  parseInteger,
  parseIdentifier,
  parseRule,
  compareIds,
};
