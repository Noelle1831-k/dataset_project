"use strict";

// Tokenizer and strict argument validators for the MealBox protocol.

const MAX_ID = 999999;
const MAX_PREP = 1440;
const MAX_PRICE = 500000;
const MAX_CALS = 5000;
const MAX_DAY = 6;
const NAME_LIMIT = 24;
const INT_LIMIT = 1000000000000;

function tokenize(line) {
  const raw = line.split(/\s+/);
  const toks = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i].length > 0) {
      toks.push(raw[i]);
    }
  }
  return toks;
}

function parse_int(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (tok[0] === "-") {
    sign = -1;
    index = 1;
  }
  if (index >= tok.length) {
    return null;
  }
  let value = 0;
  while (index < tok.length) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function in_range(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  if (value < low) {
    return false;
  }
  return value <= high;
}

function is_name(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > NAME_LIMIT) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (digit || lower || upper || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parse_command(line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return [];
  }
  toks[0] = toks[0].toUpperCase();
  return toks;
}

function check_arity(toks, expected) {
  return toks.length === expected;
}

module.exports = {
  MAX_ID,
  MAX_PREP,
  MAX_PRICE,
  MAX_CALS,
  MAX_DAY,
  NAME_LIMIT,
  tokenize,
  parse_int,
  in_range,
  is_name,
  parse_command,
  check_arity,
};
