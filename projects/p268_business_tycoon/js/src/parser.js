"use strict";

// Tokenizing plus strict integer and identifier validation helpers.

const MAX_NAME = 24;
const MAX_SKU = 12;
const INT_LIMIT = 1000000000000000;

class Err extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokens(line) {
  return line.split(/\s+/).filter((piece) => piece.length > 0);
}

function toInt(tok) {
  if (tok === undefined || tok === "") {
    throw new Err("ARG");
  }
  let sign = 1;
  let i = 0;
  if (tok[0] === "-") {
    sign = -1;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i >= tok.length) {
    throw new Err("ARG");
  }
  let total = 0;
  while (i < tok.length) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      throw new Err("ARG");
    }
    total = total * 10 + (code - 48);
    if (total > INT_LIMIT) {
      throw new Err("ARG");
    }
    i += 1;
  }
  return sign * total;
}

// Integer floor division without relying on floating half-rounding.
function idiv(num, den) {
  let q = Math.floor(num / den);
  let rest = num - q * den;
  if (rest < 0) {
    q -= 1;
    rest += den;
  }
  if (rest >= den) {
    q += 1;
  }
  return q;
}

function isWord(tok, upper) {
  if (tok === undefined || tok.length === 0 || tok.length > MAX_SKU) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const capital = ch >= "A" && ch <= "Z";
    if (ch === "_") {
      continue;
    }
    if (upper) {
      if (!(digit || capital)) {
        return false;
      }
    } else if (!(digit || lower || capital)) {
      return false;
    }
  }
  return true;
}

function need(toks, count) {
  if (toks.length !== count) {
    throw new Err("SYNTAX");
  }
}

function argInt(toks, index) {
  if (index >= toks.length) {
    throw new Err("SYNTAX");
  }
  return toInt(toks[index]);
}

function inRange(value, lo, hi) {
  if (value < lo || value > hi) {
    throw new Err("DOMAIN");
  }
  return value;
}

function nameArg(tok) {
  if (tok === undefined || tok.length > MAX_NAME) {
    throw new Err("ARG");
  }
  if (!isWord(tok, false)) {
    throw new Err("ARG");
  }
  return tok;
}

function skuArg(tok) {
  if (!isWord(tok, true)) {
    throw new Err("ARG");
  }
  return tok;
}

module.exports = {
  Err,
  MAX_NAME,
  MAX_SKU,
  tokens,
  toInt,
  idiv,
  isWord,
  need,
  argInt,
  inRange,
  nameArg,
  skuArg,
};
