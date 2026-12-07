"use strict";

// Line tokenizer and strict scalar parsers for the Gravity Speedway protocol.

const MAX_INT = 2000000000;
const ID_MAX = 16;

function tokenize(line) {
  const tokens = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur.length > 0) {
        tokens.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    tokens.push(cur);
  }
  return tokens;
}

function parseInteger(tok) {
  if (!tok) {
    return null;
  }
  let i = 0;
  let neg = false;
  const head = tok.charAt(0);
  if (head === "+" || head === "-") {
    neg = head === "-";
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  let val = 0;
  while (i < tok.length) {
    const ch = tok.charAt(i);
    if (ch < "0" || ch > "9") {
      return null;
    }
    val = val * 10 + (ch.charCodeAt(0) - 48);
    if (val > MAX_INT) {
      return null;
    }
    i += 1;
  }
  return neg ? -val : val;
}

function parseId(tok) {
  if (!tok || tok.length > ID_MAX) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok.charAt(i);
    const good = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
    if (!good && ch !== "_" && ch !== "-") {
      return null;
    }
  }
  return tok;
}

function inRange(tok, lo, hi) {
  const val = parseInteger(tok);
  if (val === null) {
    return null;
  }
  if (val < lo || val > hi) {
    return null;
  }
  return val;
}

function arityOk(args, want) {
  return args.length === want;
}

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function emit(text) {
  console.log(text);
}

module.exports = {
  MAX_INT,
  ID_MAX,
  tokenize,
  parseInteger,
  parseId,
  inRange,
  arityOk,
  compareIds,
  emit,
};
