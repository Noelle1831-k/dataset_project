"use strict";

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
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    parts.push(cur);
  }
  return parts;
}

function parseInteger(tok, lo, hi) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  let neg = false;
  if (body[0] === "-") {
    neg = true;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let val = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    val = val * 10 + (code - 48);
    if (val > 4000000000) {
      return null;
    }
  }
  if (neg) {
    val = -val;
  }
  if (val < lo || val > hi) {
    return null;
  }
  return val;
}

function parseIdent(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (!/^[A-Za-z0-9_-]{1,15}$/.test(tok)) {
    return null;
  }
  return tok;
}

function parseInts(tokens, lo, hi) {
  const vals = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const v = parseInteger(tokens[i], lo, hi);
    if (v === null) {
      return null;
    }
    vals.push(v);
  }
  return vals;
}

module.exports = { tokenize, parseInteger, parseIdent, parseInts };
