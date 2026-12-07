"use strict";

const DIMS = ["length", "mass", "volume", "temp", "time"];
const NAME_MAX = 24;
const BATCH_MAX = 12;
const VALUE_MAX = 100000000;
const FACTOR_MIN = 1;
const FACTOR_MAX = 1000000;
const OFFSET_ABS = 1000000;

function splitLine(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  const raw = text.split(/\s+/);
  const toks = [];
  for (const tok of raw) {
    if (tok !== "") {
      toks.push(tok);
    }
  }
  return toks;
}

function parseSignedInt(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body[0] === "+") {
    body = body.slice(1);
  } else if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  if (body.length > 12) {
    return null;
  }
  let mag = 0;
  for (let i = 0; i < body.length; i += 1) {
    mag = mag * 10 + (body.charCodeAt(i) - 48);
  }
  return sign * mag;
}

function parseName(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length < 1 || tok.length > NAME_MAX) {
    return null;
  }
  const first = tok[0];
  if (first < "a" || first > "z") {
    return null;
  }
  for (let i = 1; i < tok.length; i += 1) {
    const ch = tok[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || digit || ch === "_")) {
      return null;
    }
  }
  return tok;
}

function parseDim(tok) {
  let found = null;
  for (const dim of DIMS) {
    if (dim === tok) {
      found = dim;
      break;
    }
  }
  return found;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function clampCount(count, limit) {
  if (count < 0) {
    return 0;
  }
  if (count > limit) {
    return limit;
  }
  return count;
}

module.exports = {
  DIMS,
  NAME_MAX,
  BATCH_MAX,
  VALUE_MAX,
  FACTOR_MIN,
  FACTOR_MAX,
  OFFSET_ABS,
  splitLine,
  parseSignedInt,
  parseName,
  parseDim,
  inRange,
  clampCount,
};
