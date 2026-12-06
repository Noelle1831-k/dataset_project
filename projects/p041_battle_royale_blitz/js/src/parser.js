"use strict";

const DIGITS = "0123456789";

function tokenize(line) {
  const parts = [];
  let cur = "";
  const text = line.trim();
  for (const ch of text) {
    if (ch === " " || ch === "\t") {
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

function isIntToken(tok) {
  if (!tok) {
    return false;
  }
  let body = tok;
  if (body[0] === "-" || body[0] === "+") {
    body = body.slice(1);
  }
  if (!body) {
    return false;
  }
  for (const ch of body) {
    if (DIGITS.indexOf(ch) < 0) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  const val = Number(tok);
  if (!Number.isSafeInteger(val) || val < -1000000000 || val > 1000000000) {
    return null;
  }
  return val;
}

function parseId(tok) {
  if (!tok || tok.length > 32) {
    return null;
  }
  for (const ch of tok) {
    if (ch === " " || ch === "\t") {
      return null;
    }
  }
  return tok;
}

function parseCmd(line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return { name: null, args: [] };
  }
  return { name: toks[0].toUpperCase(), args: toks.slice(1) };
}

function badArgs() {
  return "ERR BAD_ARGS";
}

function err(code) {
  return "ERR " + code;
}

module.exports = { tokenize, isIntToken, parseIntStrict, parseId, parseCmd, badArgs, err };
