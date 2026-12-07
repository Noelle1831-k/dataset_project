"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function isInt(tok) {
  if (!tok) {
    return false;
  }
  let i = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    i = 1;
    if (tok.length === 1) {
      return false;
    }
  }
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseIntStrict(tok) {
  if (!isInt(tok)) {
    return null;
  }
  let sign = 1;
  let i = 0;
  if (tok[0] === "-") {
    sign = -1;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  let value = 0;
  while (i < tok.length) {
    value = value * 10 + (tok.charCodeAt(i) - 48);
    i += 1;
  }
  return sign * value;
}

function parseUInt(tok) {
  if (!tok || tok[0] === "-") {
    return null;
  }
  const value = parseIntStrict(tok);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parseSide(tok) {
  if (tok === "*") {
    return -1;
  }
  const value = parseUInt(tok);
  if (value === null || value > 1) {
    return null;
  }
  return value;
}

function parseKind(tok) {
  if (tok === "*") {
    return -1;
  }
  const value = parseUInt(tok);
  if (value === null || value > 2) {
    return null;
  }
  return value;
}

function validId(tok) {
  if (!tok || tok.length > 16) {
    return false;
  }
  let i = 0;
  while (i < tok.length) {
    if (ID_CHARS.indexOf(tok[i]) < 0) {
      return false;
    }
    i += 1;
  }
  return true;
}

function inBounds(value, lo, hi) {
  return value >= lo && value <= hi;
}

function chebyshev(x0, y0, x1, y1) {
  const dx = Math.abs(x0 - x1);
  const dy = Math.abs(y0 - y1);
  return dx > dy ? dx : dy;
}

function checkArity(tokens, expected) {
  return tokens.length === expected + 1;
}

module.exports = {
  tokenize,
  isInt,
  parseIntStrict,
  parseUInt,
  parseSide,
  parseKind,
  validId,
  inBounds,
  chebyshev,
  checkArity,
};
