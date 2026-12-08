"use strict";

const MAX_TOKENS = 64;
const MAX_LINE = 512;

function splitLine(line) {
  const text = line.replace(/\r$/, "");
  if (text.length > MAX_LINE) {
    return { ok: false, tokens: [] };
  }
  const tokens = text.trim().length === 0 ? [] : text.trim().split(/\s+/);
  if (tokens.length > MAX_TOKENS) {
    return { ok: false, tokens: [] };
  }
  return { ok: true, tokens };
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  if (!/^-?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseKeyValue(token) {
  if (typeof token !== "string" || token.split("=").length !== 2) {
    return null;
  }
  const pieces = token.split("=");
  if (pieces[0].length === 0 || pieces[1].length === 0) {
    return null;
  }
  return { key: pieces[0].toLowerCase(), value: pieces[1] };
}

function validIdentifier(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 16) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!upper && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function validTitle(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 24) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const alpha = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

module.exports = {
  splitLine,
  parseIntStrict,
  inRange,
  parseKeyValue,
  validIdentifier,
  validTitle,
};
