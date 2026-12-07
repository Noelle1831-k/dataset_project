"use strict";

// Line tokenizer, strict numeric parsing and shared constants.

const MAX_UNITS = 8;
const MAX_ENEMIES = 256;
const MAX_HISTORY = 32;
const MAX_LEVEL = 5;

const RIFLES = [
  { name: "MK1", power: 2, range: 6, acc: 7500, cost: 40 },
  { name: "MK2", power: 3, range: 9, acc: 8000, cost: 90 },
  { name: "M24", power: 5, range: 12, acc: 8500, cost: 160 },
];

function tokenize(line) {
  const parts = [];
  let buf = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t") {
      if (buf !== "") {
        parts.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf !== "") {
    parts.push(buf);
  }
  return parts;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let sign = 1;
  let body = text;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    body = text.slice(1);
  }
  if (body === "" || body.length > 12) {
    return null;
  }
  let total = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > 100000000) {
      return null;
    }
  }
  return sign * total;
}

function validId(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !upper && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function findRifle(name) {
  for (let i = 0; i < RIFLES.length; i += 1) {
    if (RIFLES[i].name === name) {
      return i;
    }
  }
  return -1;
}

function inBounds(state, x, y) {
  if (state === null || !state.inited) {
    return false;
  }
  return x >= 0 && x < state.w && y >= 0 && y < state.h;
}

module.exports = {
  MAX_UNITS,
  MAX_ENEMIES,
  MAX_HISTORY,
  MAX_LEVEL,
  RIFLES,
  tokenize,
  parseInteger,
  validId,
  findRifle,
  inBounds,
};
