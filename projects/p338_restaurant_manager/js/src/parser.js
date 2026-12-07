"use strict";

const MAX_NAME = 16;
const INT_LIMIT = 2147483647;

function tokenize(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body.startsWith("-")) {
    sign = -1;
    body = body.slice(1);
  } else if (body.startsWith("+")) {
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
    if (value > INT_LIMIT) {
      return null;
    }
  }
  return sign * value;
}

function parseName(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > MAX_NAME) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok.charAt(i);
    if (!(ch >= "a" && ch <= "z") && !(ch >= "A" && ch <= "Z") && ch !== "_") {
      return null;
    }
  }
  return tok;
}

function arity(tokens, expect) {
  return tokens.length === expect;
}

module.exports = { MAX_NAME, tokenize, parseInteger, parseName, arity };
