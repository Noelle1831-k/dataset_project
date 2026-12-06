"use strict";

const DIGITS = "0123456789";
const NAME_RE = /^[A-Za-z0-9_-]{1,32}$/;
const KINDS = ["SECURITY", "RETAIL", "SPORTS"];

function tokenize(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function parseIntStrict(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const s = String(tok);
  if (s.length === 0) {
    return null;
  }
  let i = 0;
  let sign = 1;
  if (s[0] === "-" || s[0] === "+") {
    if (s[0] === "-") {
      sign = -1;
    }
    i = 1;
  }
  if (i >= s.length) {
    return null;
  }
  let value = 0;
  while (i < s.length) {
    const ch = s[i];
    if (DIGITS.indexOf(ch) < 0) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 2147483648) {
      return null;
    }
    i += 1;
  }
  value = value * sign;
  if (value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function parseRange(tok, lo, hi) {
  const value = parseIntStrict(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function validName(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  return NAME_RE.test(String(tok));
}

function parseKind(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  for (let i = 0; i < KINDS.length; i += 1) {
    if (tok === KINDS[i]) {
      return KINDS[i];
    }
  }
  return null;
}

function parseScope(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  if (tok === "ALL") {
    return "ALL";
  }
  if (validName(tok)) {
    return tok;
  }
  return null;
}

function splitLines(text) {
  const raw = text.split("\n");
  return raw;
}

module.exports = {
  tokenize,
  parseIntStrict,
  parseRange,
  validName,
  parseKind,
  parseScope,
  splitLines,
};
