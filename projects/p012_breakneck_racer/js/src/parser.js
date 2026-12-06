"use strict";

const ID_MAX = 24;
const IDENT_RE = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isIdent(tok) {
  if (tok === undefined) {
    return false;
  }
  if (tok.length === 0 || tok.length > ID_MAX) {
    return false;
  }
  return IDENT_RE.test(tok);
}

function toInt(tok) {
  if (tok === undefined || tok.length === 0) {
    return null;
  }
  const seen = /^[+-]?[0-9]+$/.exec(tok);
  if (seen === null) {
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
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  if (body !== "0" && body[0] === "0") {
    return null;
  }
  return sign * parseInt(body, 10);
}

function parseUint(tok, low, high) {
  const val = toInt(tok);
  if (val === null) {
    return null;
  }
  if (val < low || val > high) {
    return null;
  }
  return val;
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return [null, "ARG"];
  }
  const name = tokens[0].toUpperCase();
  return [name, tokens.slice(1)];
}

module.exports = { tokenize, isIdent, toInt, parseUint, parseCommand };
