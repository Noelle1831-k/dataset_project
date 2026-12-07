"use strict";

const STYLES = ["grid", "dots", "stripes", "checker", "weave"];
const STYLE_CODES = { grid: 1, dots: 2, stripes: 3, checker: 4, weave: 5 };
const MOD = 1000000007;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts.filter((part) => part.length > 0);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let text = tok;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    text = text.slice(1);
  } else if (text[0] === "+") {
    text = text.slice(1);
  }
  if (text === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 100000000) {
      return null;
    }
  }
  return sign * value;
}

function parseStyle(tok) {
  if (Object.prototype.hasOwnProperty.call(STYLE_CODES, tok)) {
    return STYLE_CODES[tok];
  }
  return -1;
}

function parseColor(tok) {
  if (tok === undefined || tok === null || tok.length < 1 || tok.length > 16) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "#") {
      return null;
    }
  }
  return hashToken(tok);
}

function hashToken(tok) {
  let h = 0;
  for (let i = 0; i < tok.length; i += 1) {
    h = (h * 131 + tok.charCodeAt(i)) % MOD;
  }
  return h;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = { STYLES, STYLE_CODES, MOD, tokenize, parseInteger, parseStyle, parseColor, hashToken, inRange };
