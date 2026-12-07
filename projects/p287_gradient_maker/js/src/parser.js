"use strict";

const TYPES = ["linear", "radial"];
const FIELDS = ["type", "angle", "opacity"];
const METRICS = ["stops", "span", "alpha", "lum"];
const FILTERS = ["all", "linear", "radial", "dark", "bright"];
const HEX_DIGITS = "0123456789ABCDEF";

function tokens(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function asInt(tok) {
  if (!tok || tok.length > 9) {
    return null;
  }
  let i = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    i = 1;
  }
  if (i === tok.length) {
    return null;
  }
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    i += 1;
  }
  return Number(tok);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function isAsciiAlnum(ch) {
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  return ch >= "A" && ch <= "Z";
}

function validId(tok) {
  if (tok.length < 1 || tok.length > 16) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function normHex(tok) {
  if (tok.length !== 6) {
    return null;
  }
  let out = "";
  for (let i = 0; i < 6; i += 1) {
    const up = tok[i].toUpperCase();
    if (!HEX_DIGITS.includes(up)) {
      return null;
    }
    out += up;
  }
  return out;
}

function pick(tok, options) {
  for (let i = 0; i < options.length; i += 1) {
    if (tok === options[i]) {
      return options[i];
    }
  }
  return null;
}

module.exports = {
  TYPES, FIELDS, METRICS, FILTERS,
  tokens, asInt, inRange, validId, normHex, pick,
};
