"use strict";

const MAX_ID_LEN = 16;
const MAX_TOKEN_LEN = 32;
const MAX_PAGES = 20000;
const MAX_WORDS = 100000;
const MAX_CHAPTER = 999;

const KINDS = ["text", "highlight", "audio", "image"];
const KIND_WEIGHT = { text: 1, highlight: 3, audio: 5, image: 2 };

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function validId(tok) {
  if (tok.length < 1 || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!(isLetter(ch) || isDigit(ch) || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function validToken(tok) {
  if (tok.length < 1 || tok.length > MAX_TOKEN_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parseUint(tok, lo, hi, code) {
  if (tok.length < 1 || tok.length > 9) {
    throw new ParseError(code);
  }
  let digits = 0;
  for (let i = 0; i < tok.length; i += 1) {
    if (!isDigit(tok[i])) {
      throw new ParseError(code);
    }
    digits += 1;
  }
  if (digits !== tok.length) {
    throw new ParseError(code);
  }
  const value = Number(tok);
  if (value < lo || value > hi) {
    throw new ParseError(code);
  }
  return value;
}

function requireId(tok) {
  if (!validId(tok)) {
    throw new ParseError("BAD_ID");
  }
  return tok;
}

function requireToken(tok) {
  if (!validToken(tok)) {
    throw new ParseError("BAD_TOKEN");
  }
  return tok;
}

function kindWeight(kind) {
  const weight = KIND_WEIGHT[kind];
  if (weight === undefined) {
    return -1;
  }
  return weight;
}

function noteScore(chapter, kind, words) {
  const weight = kindWeight(kind);
  if (weight < 0) {
    return -1;
  }
  return words * weight + chapter * 10;
}

module.exports = {
  MAX_ID_LEN,
  MAX_TOKEN_LEN,
  MAX_PAGES,
  MAX_WORDS,
  MAX_CHAPTER,
  KINDS,
  KIND_WEIGHT,
  ParseError,
  isDigit,
  isLetter,
  tokenize,
  validId,
  validToken,
  parseUint,
  requireId,
  requireToken,
  kindWeight,
  noteScore,
};
