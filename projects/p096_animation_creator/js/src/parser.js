"use strict";

const LOWER = "abcdefghijklmnopqrstuvwxyz";
const DIGITS = "0123456789";
const NAME_EXTRA = "_-";
const KINDS = ["char", "prop", "scene", "fx"];
const EASES = ["linear", "easein", "easeout"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((tok) => tok !== "");
}

function isDigitToken(tok) {
  let body = tok;
  if (body[0] === "-" || body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return false;
  }
  for (const ch of body) {
    if (!DIGITS.includes(ch)) {
      return false;
    }
  }
  return true;
}

function parseRange(tok, lo, hi) {
  if (!isDigitToken(tok)) {
    return null;
  }
  const value = Number(tok);
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseId(tok) {
  return parseRange(tok, 1, 9999);
}

function parseFrame(tok) {
  return parseRange(tok, 0, 100000);
}

function parseCoord(tok) {
  return parseRange(tok, -1000000, 1000000);
}

function validName(tok) {
  if (tok === "" || tok.length > 24) {
    return false;
  }
  if (!LOWER.includes(tok[0])) {
    return false;
  }
  for (const ch of tok.slice(1)) {
    if (!LOWER.includes(ch) && !DIGITS.includes(ch) && !NAME_EXTRA.includes(ch)) {
      return false;
    }
  }
  return true;
}

function kindCode(tok) {
  let index = 0;
  while (index < KINDS.length) {
    if (KINDS[index] === tok) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function easeCode(tok) {
  for (let i = 0; i < EASES.length; i += 1) {
    if (EASES[i] === tok) {
      return i;
    }
  }
  return -1;
}

function truncDiv(num, den) {
  if (num >= 0) {
    return Math.floor(num / den);
  }
  return -Math.floor(-num / den);
}

module.exports = {
  KINDS,
  EASES,
  tokenize,
  isDigitToken,
  parseRange,
  parseId,
  parseFrame,
  parseCoord,
  validName,
  kindCode,
  easeCode,
  truncDiv,
};
