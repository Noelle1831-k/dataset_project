"use strict";

const KINDS = ["SHAPE", "IMAGE", "ICON", "NOTE"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (tok.length === start) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = parseInt(tok, 10);
  if (Number.isNaN(value) || !Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseBounded(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function isIdent(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > 16) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const isLower = ch >= "a" && ch <= "z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!isLower && !isDigit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseKind(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  const upper = tok.toUpperCase();
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === upper) {
      return upper;
    }
  }
  return null;
}

function areaOf(elem) {
  return elem.w * elem.h;
}

function squaredDistance(ax, ay, aw, ah, bx, by, bw, bh) {
  const dx = bx * 2 + bw - (ax * 2 + aw);
  const dy = by * 2 + bh - (ay * 2 + ah);
  return Math.floor((dx * dx + dy * dy) / 4);
}

function insideBox(elem, bx, by, bw, bh) {
  if (elem.x < bx || elem.y < by) {
    return false;
  }
  if (elem.x + elem.w > bx + bw) {
    return false;
  }
  if (elem.y + elem.h > by + bh) {
    return false;
  }
  return true;
}

module.exports = {
  KINDS,
  tokenize,
  parseInteger,
  parseBounded,
  isIdent,
  parseKind,
  areaOf,
  squaredDistance,
  insideBox,
};
