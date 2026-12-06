"use strict";

// Token scanning and strict integer / domain validation helpers.

function tokenize(line) {
  return line.trim().split(/\s+/).filter((tok) => tok.length > 0);
}

function digitBody(tok) {
  if (!tok) {
    return null;
  }
  let body = tok;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  return body;
}

function parseInteger(tok) {
  const body = digitBody(tok);
  if (body === null) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (body[i] < "0" || body[i] > "9") {
      return null;
    }
  }
  const value = Number(tok);
  if (value > 1000000000 || value < -1000000000) {
    return null;
  }
  return value;
}

function parseRange(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function isSymptom(tok) {
  if (!tok || tok.length > 32) {
    return false;
  }
  if (tok[0] < "a" || tok[0] > "z") {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function isSelector(tok) {
  if (tok === "*") {
    return true;
  }
  return isSymptom(tok);
}

function startsWith(text, prefix) {
  if (prefix.length > text.length) {
    return false;
  }
  let index = 0;
  while (index < prefix.length) {
    if (text[index] !== prefix[index]) {
      return false;
    }
    index += 1;
  }
  return true;
}

module.exports = {
  tokenize,
  parseInteger,
  parseRange,
  isSymptom,
  isSelector,
  startsWith,
};
