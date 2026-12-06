"use strict";

function tokenize(line) {
  const parts = line.trim().split(/[ \t\r\n]+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      out.push(parts[i]);
    }
  }
  return out;
}

function isIdent(tok) {
  if (!tok || tok.length > 32) {
    return false;
  }
  let i = 0;
  while (i < tok.length) {
    const ch = tok[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (!(isDigit || isUpper || isLower || ch === "_" || ch === "-")) {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseIntTok(tok, lo, hi) {
  if (!tok) {
    return null;
  }
  let i = 0;
  let neg = false;
  if (tok[0] === "-") {
    neg = true;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  if (tok.length - i > 9) {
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
  if (neg) {
    val = -val;
  }
  if (val < lo || val > hi) {
    return null;
  }
  return val;
}

function validKind(tok) {
  return tok === "MOD" || tok === "CLASS";
}

function validFilter(tok) {
  return tok === "MOD" || tok === "CLASS" || tok === "ALL";
}

module.exports = {
  tokenize,
  isIdent,
  parseIntTok,
  validKind,
  validFilter,
};
