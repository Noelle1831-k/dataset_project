"use strict";

// Line tokenizing and strict integer/name validation for Sniper Squad.

const MAX_TOKEN = 16;

function tokens(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  if (parts.length > MAX_TOKEN) {
    return [];
  }
  return parts;
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 9) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 8) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  if (body[0] === "0" && body.length > 1) {
    return null;
  }
  return sign * parseInt(body, 10);
}

function inRange(value, lo, hi) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= lo && value <= hi;
}

function parseName(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 16) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !upper && !digit && ch !== "_") {
      return null;
    }
  }
  return text;
}

function needArgc(list, count) {
  return list.length === count;
}

module.exports = { tokens, parseIntStrict, inRange, parseName, needArgc };
