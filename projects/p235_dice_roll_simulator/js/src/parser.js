"use strict";

function tokenize(line) {
  const parts = line.split(/\s+/);
  const toks = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      toks.push(parts[i]);
    }
  }
  return toks;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 2147483647) {
      return null;
    }
  }
  return sign * value;
}

function parseRange(tok, lo, hi) {
  const val = parseInteger(tok);
  if (val === null || val < lo || val > hi) {
    return null;
  }
  return val;
}

function arity(toks, expected) {
  return toks.length === expected;
}

function fail(code) {
  return "ERR " + code;
}

module.exports = { tokenize, parseInteger, parseRange, arity, fail };
