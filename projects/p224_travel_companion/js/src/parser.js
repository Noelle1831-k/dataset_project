"use strict";

const MODES = ["walk", "bike", "bus", "train", "car", "ferry"];
const FIELDS = ["name", "mode", "start", "end", "dist", "cost"];
const KEYS = ["cost", "dist", "dur", "value"];

const ID_MAX = 16;
const NAME_MAX = 24;
const START_MAX = 1440;
const DIST_MAX = 100000;
const COST_MAX = 1000000;
const K_MAX = 200;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function allDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, lo, hi) {
  let sign = 1;
  let body = token;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    throw new ParseError("ARG");
  }
  if (!allDigits(body)) {
    throw new ParseError("ARG");
  }
  const value = sign * Number(body);
  if (value < lo || value > hi) {
    throw new ParseError("ARG");
  }
  return value;
}

function parseId(token) {
  if (token.length < 1 || token.length > ID_MAX) {
    throw new ParseError("ID");
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const ok = (ch >= "0" && ch <= "9") || (ch >= "a" && ch <= "z") ||
      (ch >= "A" && ch <= "Z") || ch === "_" || ch === "-";
    if (!ok) {
      throw new ParseError("ID");
    }
  }
  return token;
}

function parseName(token) {
  if (token.length < 1 || token.length > NAME_MAX) {
    throw new ParseError("ARG");
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      throw new ParseError("ARG");
    }
  }
  return token;
}

function lowerIn(token, allowed) {
  const low = token.toLowerCase();
  for (let i = 0; i < allowed.length; i += 1) {
    if (allowed[i] === low) {
      return low;
    }
  }
  throw new ParseError("ARG");
}

function parseMode(token) {
  return lowerIn(token, MODES);
}

function parseField(token) {
  return lowerIn(token, FIELDS);
}

function parseKey(token) {
  return lowerIn(token, KEYS);
}

function parseOptionalInt(token, lo, hi) {
  if (token === "*") {
    return null;
  }
  return parseIntStrict(token, lo, hi);
}

function requireArgs(args, count) {
  if (args.length !== count) {
    throw new ParseError("SYNTAX");
  }
  return args;
}

module.exports = {
  MODES, FIELDS, KEYS, ID_MAX, NAME_MAX, START_MAX, DIST_MAX, COST_MAX, K_MAX,
  ParseError, tokenize, parseIntStrict, parseId, parseName, parseMode,
  parseField, parseKey, parseOptionalInt, requireArgs
};
