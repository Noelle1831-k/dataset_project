"use strict";

const MAX_ID_LEN = 12;
const MAX_TITLE_LEN = 24;
const MAX_TIME = 1440;
const MAX_PRIORITY = 5;

function tokenize(line) {
  const raw = line.trim().split(" ");
  const out = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i] !== "") {
      out.push(raw[i]);
    }
  }
  return out;
}

function isToken(tok, limit) {
  if (!tok || tok.length > limit) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const alphaNum = (ch >= "0" && ch <= "9") || (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!alphaNum && ch !== "_" && ch !== "-" && ch !== ".") {
      return false;
    }
  }
  return true;
}

function parse_int(tok) {
  if (!tok) {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  return sign * value;
}

function checkPriority(value) {
  return value >= 1 && value <= MAX_PRIORITY;
}

function checkSlot(start, duration) {
  if (duration < 1) {
    return false;
  }
  if (start < 0 || start >= MAX_TIME) {
    return false;
  }
  return start + duration <= MAX_TIME;
}

function checkWindow(start, end) {
  return start >= 0 && end <= MAX_TIME && start < end;
}

function checkId(tok) {
  return isToken(tok, MAX_ID_LEN);
}

function checkTitle(tok) {
  return isToken(tok, MAX_TITLE_LEN);
}

module.exports = {
  MAX_ID_LEN,
  MAX_TITLE_LEN,
  MAX_TIME,
  MAX_PRIORITY,
  tokenize,
  isToken,
  parse_int,
  checkPriority,
  checkSlot,
  checkWindow,
  checkId,
  checkTitle,
};
