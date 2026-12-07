"use strict";
// Lexical helpers: whitespace tokenization, strict integers, ids, and filters.
const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const MAX_INT_DIGITS = 12;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const negative = token[0] === "-";
  const body = negative ? token.slice(1) : token;
  if (body.length === 0 || body.length > MAX_INT_DIGITS || !/^\d+$/.test(body)) {
    return null;
  }
  const value = Number(body);
  return negative ? -value : value;
}

function validId(token) {
  return typeof token === "string" && ID_PATTERN.test(token);
}

function splitFilter(token) {
  const operators = ["<=", ">=", "=", "<", ">"];
  for (const operator of operators) {
    const position = token.indexOf(operator);
    if (position > 0 && position + operator.length < token.length) {
      return {
        field: token.slice(0, position),
        operator,
        value: token.slice(position + operator.length)
      };
    }
  }
  return null;
}

module.exports = { tokenize, parseInteger, validId, splitFilter };
