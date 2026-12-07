"use strict";

// Line tokenizer plus strict integer and field validators.
const ALNUM_EXTRA = "_-";

function tokenize(line) {
  const parts = [];
  let buf = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t") {
      if (buf.length > 0) {
        parts.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf.length > 0) {
    parts.push(buf);
  }
  return parts;
}

function parseSigned(tok) {
  if (!tok) {
    return null;
  }
  let i = 0;
  let sign = 1;
  if (tok[0] === "+" || tok[0] === "-") {
    if (tok[0] === "-") {
      sign = -1;
    }
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  let val = 0;
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    val = val * 10 + (ch.charCodeAt(0) - 48);
    i += 1;
  }
  return sign * val;
}

function inRange(val, lo, hi) {
  if (val === null || val === undefined) {
    return false;
  }
  return val >= lo && val <= hi;
}

function validCategory(name) {
  if (!name || name.length > 16) {
    return false;
  }
  for (const ch of name) {
    if (/[0-9A-Za-z]/.test(ch)) {
      continue;
    }
    if (ALNUM_EXTRA.includes(ch)) {
      continue;
    }
    return false;
  }
  return true;
}

function parseId(tok) {
  const val = parseSigned(tok);
  return inRange(val, 1, 100000) ? val : null;
}

function parseAmount(tok) {
  const val = parseSigned(tok);
  return inRange(val, 1, 100000000) ? val : null;
}

function parseDay(tok) {
  const val = parseSigned(tok);
  return inRange(val, 1, 31) ? val : null;
}

function parseBudget(tok) {
  const val = parseSigned(tok);
  return inRange(val, 0, 100000000) ? val : null;
}

function parseRankK(tok) {
  const val = parseSigned(tok);
  return inRange(val, 1, 50) ? val : null;
}

module.exports = {
  tokenize,
  parseSigned,
  inRange,
  validCategory,
  parseId,
  parseAmount,
  parseDay,
  parseBudget,
  parseRankK,
};
