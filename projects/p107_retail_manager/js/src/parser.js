"use strict";

const MAX_PRICE = 100000;
const MAX_COST = 100000;
const MAX_QTY = 5000;
const MAX_DAYS = 30;
const MAX_WAGE = 5000;
const MAX_STAFF = 6;
const MAX_CASH = 100000000;
const MAX_CAPACITY = 10000;
const MAX_RANK = 20;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let sign = 1;
  let body = tok;
  if (tok[0] === "-") {
    sign = -1;
    body = tok.slice(1);
  } else if (tok[0] === "+") {
    return null;
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  let value = 0;
  for (const ch of body) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function inRange(value, low, high) {
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

function validId(tok) {
  if (!tok || tok.length > 16) {
    return false;
  }
  const first = tok[0];
  const alnum = (ch) => (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
  if (!alnum(first)) {
    return false;
  }
  for (const ch of tok) {
    if (alnum(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

module.exports = {
  MAX_PRICE,
  MAX_COST,
  MAX_QTY,
  MAX_DAYS,
  MAX_WAGE,
  MAX_STAFF,
  MAX_CASH,
  MAX_CAPACITY,
  MAX_RANK,
  tokenize,
  parseInteger,
  inRange,
  validId,
};
