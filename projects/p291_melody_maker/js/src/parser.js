"use strict";

const MAX_ID_LEN = 15;
const INT_LIMIT = 1000000;
const DIGITS = "0123456789";
const ID_EXTRA = "_-";

function tokenize(line) {
  const tokens = [];
  let buf = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\v" || ch === "\f") {
      if (buf.length > 0) {
        tokens.push(buf);
        buf = "";
      }
      continue;
    }
    buf += ch;
  }
  if (buf.length > 0) {
    tokens.push(buf);
  }
  return tokens;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseInteger(tok) {
  if (!tok || tok.length === 0) {
    return null;
  }
  let sign = 1;
  let idx = 0;
  if (tok[0] === "-") {
    sign = -1;
    idx = 1;
  } else if (tok[0] === "+") {
    idx = 1;
  }
  const body = tok.slice(idx);
  if (body.length === 0 || body.length > 7) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  if (value > INT_LIMIT) {
    return null;
  }
  return sign * value;
}

function validId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  const head = tok[0];
  const lowered = head.toLowerCase();
  if (!((lowered >= "a" && lowered <= "z") || head === "_")) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i].toLowerCase();
    if ((ch >= "a" && ch <= "z") || isDigit(tok[i]) || ID_EXTRA.indexOf(tok[i]) >= 0) {
      continue;
    }
    return false;
  }
  return true;
}

function upper(tok) {
  let out = "";
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch >= "a" && ch <= "z") {
      out += String.fromCharCode(ch.charCodeAt(0) - 32);
    } else {
      out += ch;
    }
  }
  return out;
}

module.exports = { tokenize, parseInteger, validId, upper, MAX_ID_LEN };
