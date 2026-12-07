"use strict";

function tokenize(line) {
  const parts = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r") {
      if (cur.length > 0) {
        parts.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    parts.push(cur);
  }
  return parts;
}

function parseInteger(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseBounded(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function isId(tok) {
  if (typeof tok !== "string" || tok.length === 0 || tok.length > 32) {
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

module.exports = { tokenize, parseInteger, parseBounded, isId };
