"use strict";

const ID_RE = /^[A-Za-z0-9][A-Za-z0-9_-]{0,23}$/;
const WORD_RE = /^[A-Za-z0-9_.-]{1,32}$/;
const INT_RE = /^-?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const pieces = text.split(/\s+/);
  const command = pieces[0].toUpperCase();
  const args = {};
  for (let index = 1; index < pieces.length; index += 1) {
    const piece = pieces[index];
    const equals = piece.indexOf("=");
    if (equals < 0) {
      throw new LexError("SYNTAX");
    }
    const key = piece.slice(0, equals).toLowerCase();
    const value = piece.slice(equals + 1);
    if (key.length === 0 || value.length === 0) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG_DUP");
    }
    args[key] = value;
  }
  return { command, args };
}

function checkArgs(args, allowed, required) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG_UNKNOWN");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG_MISSING");
    }
  }
}

function parseInteger(value, low, high) {
  if (!INT_RE.test(value)) {
    throw new LexError("SYNTAX");
  }
  const number = Number(value);
  if (number < low || number > high) {
    throw new LexError("RANGE");
  }
  return number === 0 ? 0 : number;
}

function parseId(value) {
  if (!ID_RE.test(value)) {
    throw new LexError("VALUE");
  }
  return value.toUpperCase();
}

function parseWord(value) {
  if (!WORD_RE.test(value)) {
    throw new LexError("VALUE");
  }
  return value;
}

function parseStatus(value) {
  const status = value.toUpperCase();
  if (!["OPEN", "MITIGATED", "IGNORED"].includes(status)) {
    throw new LexError("VALUE");
  }
  return status;
}

module.exports = { LexError, tokenize, checkArgs, parseInteger, parseId, parseWord, parseStatus };
