"use strict";

const FORMATS = ["DOCX", "PDF", "XLSX", "CSV", "PPTX", "PNG", "JPG", "TXT"];
const DEFAULT_PRIORITY = 40;
const MAX_BYTES = 1000000000;
const MAX_PAGES = 10000;

const BASE_COST = {
  "DOCX|PDF": 40, "DOCX|TXT": 22, "DOCX|PNG": 70,
  "XLSX|CSV": 18, "XLSX|PDF": 44,
  "CSV|XLSX": 26, "CSV|PDF": 34,
  "PPTX|PDF": 52, "PPTX|PNG": 78,
  "PNG|JPG": 30, "PNG|PDF": 48,
  "JPG|PNG": 32, "JPG|PDF": 50,
  "PDF|DOCX": 60, "PDF|TXT": 28, "PDF|PNG": 66, "PDF|JPG": 62
};

const LOSS = { JPG: 12, PNG: 6, TXT: 5, CSV: 3 };
const ID_PATTERN = /^[a-z0-9_-]{1,24}$/;
const INT_PATTERN = /^[+-]?[0-9]+$/;

class Err extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function expectArgs(tokens, count) {
  if (tokens.length !== count) {
    throw new Err("SYNTAX");
  }
  return tokens;
}

function isIntToken(tok) {
  return INT_PATTERN.test(tok);
}

function parseInteger(tok, low, high) {
  if (!isIntToken(tok)) {
    throw new Err("ARG");
  }
  const value = Number(tok);
  if (value < low || value > high) {
    throw new Err("RANGE");
  }
  return value;
}

function validateId(tok) {
  if (!ID_PATTERN.test(tok)) {
    throw new Err("ID");
  }
  return tok;
}

function parseFormat(tok) {
  const upper = tok.toUpperCase();
  if (FORMATS.indexOf(upper) < 0) {
    throw new Err("FORMAT");
  }
  return upper;
}

function resolveConversion(srcTok, dstTok) {
  const src = parseFormat(srcTok);
  const dst = parseFormat(dstTok);
  if (src === dst) {
    throw new Err("SAME");
  }
  if (!BASE_COST[src + "|" + dst]) {
    throw new Err("UNSUPPORTED");
  }
  return { src: src, dst: dst };
}

function costOf(src, dst, nbytes, pages) {
  const base = BASE_COST[src + "|" + dst];
  const sizePart = Math.floor(nbytes / 4096);
  const pagePart = pages * 7;
  return base + sizePart + pagePart;
}

function qualityOf(dst, nbytes) {
  let penalty = LOSS[dst] === undefined ? 2 : LOSS[dst];
  if (nbytes > 5000000) {
    penalty += 4;
  }
  const score = 100 - penalty;
  return score < 0 ? 0 : score;
}

module.exports = {
  FORMATS,
  DEFAULT_PRIORITY,
  MAX_BYTES,
  MAX_PAGES,
  Err,
  tokenize,
  expectArgs,
  isIntToken,
  parseInteger,
  validateId,
  parseFormat,
  resolveConversion,
  costOf,
  qualityOf
};
