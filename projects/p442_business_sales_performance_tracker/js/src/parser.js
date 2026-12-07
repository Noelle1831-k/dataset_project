"use strict";

const IDENT_MAX = 24;
const AMOUNT_MAX = 100000000;
const UNITS_MAX = 100000;
const GOAL_MAX = 100000000;
const MONTH_MIN = 1;
const MONTH_MAX = 12;

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIdent(token) {
  if (token === undefined || token.length === 0) {
    return false;
  }
  if (token.length > IDENT_MAX) {
    return false;
  }
  let i = 0;
  while (i < token.length) {
    const ch = token[i];
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!(digit || upper || lower || ch === "_" || ch === "-")) {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseInteger(token) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  let body = token;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    sign = body[0] === "-" ? -1 : 1;
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let idx = 0;
  while (idx < body.length) {
    const ch = body[idx];
    if (ch < "0" || ch > "9") {
      return null;
    }
    idx += 1;
  }
  const value = Number(body) * sign;
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function checkIdent(token) {
  if (!isIdent(token)) {
    return ["ERR ARG", null];
  }
  return ["OK", token];
}

function checkAmount(token, high = AMOUNT_MAX) {
  const value = parseInteger(token);
  if (value === null) {
    return ["ERR ARG", null];
  }
  if (value < 0 || value > high) {
    return ["ERR RANGE", null];
  }
  return ["OK", value];
}

function checkUnits(token) {
  const value = parseInteger(token);
  if (value === null) {
    return ["ERR ARG", null];
  }
  if (value < 0 || value > UNITS_MAX) {
    return ["ERR RANGE", null];
  }
  return ["OK", value];
}

function checkMonth(token, allowZero) {
  const low = allowZero ? 0 : MONTH_MIN;
  const value = parseInteger(token);
  if (value === null) {
    return ["ERR ARG", null];
  }
  if (value < low || value > MONTH_MAX) {
    return ["ERR RANGE", null];
  }
  return ["OK", value];
}

function arity(tokens) {
  return tokens.length - 1;
}

module.exports = {
  IDENT_MAX,
  AMOUNT_MAX,
  UNITS_MAX,
  GOAL_MAX,
  MONTH_MIN,
  MONTH_MAX,
  splitTokens,
  isIdent,
  parseInteger,
  checkIdent,
  checkAmount,
  checkUnits,
  checkMonth,
  arity,
};
