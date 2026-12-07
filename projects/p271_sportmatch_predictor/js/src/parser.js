"use strict";

const MAX_ID_LEN = 16;
const MAX_STAT = 1000000;

function tokenize(line) {
  const parts = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur.length > 0) {
        parts.push(cur);
        cur = "";
      }
      continue;
    }
    cur += ch;
  }
  if (cur.length > 0) {
    parts.push(cur);
  }
  return parts;
}

function isId(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const low = code >= 97 && code <= 122;
    const up = code >= 65 && code <= 90;
    const dig = code >= 48 && code <= 57;
    if (!(low || up || dig || code === 95)) {
      return false;
    }
  }
  return true;
}

function parseIntToken(tok) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > 9) {
    return null;
  }
  let idx = 0;
  let neg = false;
  if (tok[0] === "-") {
    neg = true;
    idx = 1;
  } else if (tok[0] === "+") {
    idx = 1;
  }
  if (idx >= tok.length) {
    return null;
  }
  let val = 0;
  while (idx < tok.length) {
    const ch = tok[idx];
    const code = tok.charCodeAt(idx);
    if (code < 48 || code > 57) {
      return null;
    }
    val = val * 10 + (code - 48);
    idx += 1;
  }
  return neg ? -val : val;
}

function parseNonneg(tok) {
  const val = parseIntToken(tok);
  if (val === null || val < 0 || val > MAX_STAT) {
    return null;
  }
  return val;
}

function argCount(tokens, want) {
  return tokens.length - 1 === want;
}

function parseStatus(tok) {
  if (tok === "ALL" || tok === "PENDING" || tok === "EVALUATED") {
    return tok;
  }
  return null;
}

module.exports = { tokenize, isId, parseIntToken, parseNonneg, argCount, parseStatus };
