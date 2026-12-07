"use strict";

const DIGITS = "0123456789";
const LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
const ID_CHARS = LETTERS + DIGITS + "_";
const INT_LIMIT = 1000000000;

class CmdError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(tok) {
  if (tok === undefined || tok.length === 0) {
    throw new CmdError("ARG");
  }
  const negative = tok.charAt(0) === "-";
  const body = negative ? tok.slice(1) : tok;
  if (body.length === 0 || body.length > 9) {
    throw new CmdError("ARG");
  }
  for (let i = 0; i < body.length; i += 1) {
    if (DIGITS.indexOf(body.charAt(i)) < 0) {
      throw new CmdError("ARG");
    }
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
  }
  if (negative) {
    value = -value;
  }
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    throw new CmdError("ARG");
  }
  return value;
}

function parseBounded(tok, low, high) {
  const value = parseIntStrict(tok);
  if (value < low || value > high) {
    throw new CmdError("ARG");
  }
  return value;
}

function parseUint(tok) {
  const value = parseIntStrict(tok);
  if (value < 0) {
    throw new CmdError("ARG");
  }
  return value;
}

function parseId(tok) {
  if (tok === undefined || tok.length < 1 || tok.length > 8) {
    throw new CmdError("ARG");
  }
  if (LETTERS.indexOf(tok.charAt(0)) < 0) {
    throw new CmdError("ARG");
  }
  for (let i = 1; i < tok.length; i += 1) {
    if (ID_CHARS.indexOf(tok.charAt(i)) < 0) {
      throw new CmdError("ARG");
    }
  }
  return tok;
}

function requireArity(tokens, expected) {
  if (tokens.length !== expected) {
    throw new CmdError("SYNTAX");
  }
}

module.exports = {
  CmdError,
  splitTokens,
  parseIntStrict,
  parseBounded,
  parseUint,
  parseId,
  requireArity,
};
