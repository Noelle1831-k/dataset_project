"use strict";

const MAX_TOKEN_LEN = 9;
const ID_MIN_LEN = 1;
const ID_MAX_LEN = 16;

const OK_STATUS = 0;
const SYNTAX_STATUS = 1;
const RANGE_STATUS = 2;

function tokenize(line) {
  const tokens = [];
  for (const part of line.split(/\s+/)) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function commandName(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function parseInteger(tok, lo, hi) {
  if (typeof tok !== "string" || tok.length === 0) {
    return { status: SYNTAX_STATUS, value: 0 };
  }
  let body = tok;
  let negative = false;
  if (body.charAt(0) === "-") {
    negative = true;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > MAX_TOKEN_LEN) {
    return { status: SYNTAX_STATUS, value: 0 };
  }
  let digits = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body.charAt(i);
    if (!isDigit(ch)) {
      return { status: SYNTAX_STATUS, value: 0 };
    }
    digits += 1;
  }
  let value = parseInt(body, 10);
  if (negative) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return { status: RANGE_STATUS, value: value };
  }
  return { status: OK_STATUS, value: value };
}

function validId(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  if (tok.length < ID_MIN_LEN || tok.length > ID_MAX_LEN) {
    return false;
  }
  const first = tok.charAt(0);
  if (!isAlpha(first) && !isDigit(first)) {
    return false;
  }
  for (let i = 1; i < tok.length; i += 1) {
    const ch = tok.charAt(i);
    if (isAlpha(ch) || isDigit(ch)) {
      continue;
    }
    if (ch === "_" || ch === "-" || ch === ".") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInts(tokens, spec) {
  const values = [];
  for (let i = 0; i < spec.length; i += 1) {
    const parsed = parseInteger(tokens[i], spec[i][0], spec[i][1]);
    if (parsed.status !== OK_STATUS) {
      return { status: parsed.status, values: null };
    }
    values.push(parsed.value);
  }
  return { status: OK_STATUS, values: values };
}

function intError(status) {
  if (status === RANGE_STATUS) {
    return "ERR RANGE";
  }
  return "ERR ARG";
}

module.exports = {
  MAX_TOKEN_LEN,
  OK_STATUS,
  SYNTAX_STATUS,
  RANGE_STATUS,
  tokenize,
  commandName,
  parseInteger,
  parseInts,
  validId,
  isDigit,
  isAlpha,
  intError,
};
