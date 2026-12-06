"use strict";

const MAX_ID_LEN = 16;
const MAX_ARG = 1000000;
const SECTOR_MIN = 2;
const SECTOR_MAX = 64;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseUint(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value > MAX_ARG) {
    return null;
  }
  return value;
}

function parseSigned(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(body, 10) * sign;
  if (value === 0) {
    return 0;
  }
  if (value > MAX_ARG || value < -MAX_ARG) {
    return null;
  }
  return value;
}

function parseId(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return null;
    }
  }
  return text;
}

function parseSector(text) {
  const value = parseUint(text);
  if (value === null || value < SECTOR_MIN || value > SECTOR_MAX) {
    return null;
  }
  return value;
}

function bounded(text, low, high) {
  const value = parseSigned(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function boundedUint(text, low, high) {
  const value = parseUint(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function fail(code) {
  return "ERR " + code;
}

module.exports = {
  MAX_ID_LEN,
  MAX_ARG,
  SECTOR_MIN,
  SECTOR_MAX,
  tokenize,
  parseUint,
  parseSigned,
  parseId,
  parseSector,
  bounded,
  boundedUint,
  fail,
};
