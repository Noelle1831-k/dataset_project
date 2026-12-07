"use strict";

const MAX_ID_LEN = 16;
const MAX_ROOMS = 128;
const MAX_LINKS = 16;
const MAX_HISTORY = 128;
const INT_LIMIT = 1000000000;

function tokens(line) {
  return line.split(/\s+/);
}

function parseInteger(text) {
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
  const value = Number(body) * sign;
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value > INT_LIMIT || value < -INT_LIMIT) {
    return null;
  }
  return value;
}

function inRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validFlag(text) {
  const value = parseInteger(text);
  if (value === null || value !== 0 && value !== 1) {
    return null;
  }
  return value;
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_ID_LEN) {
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

module.exports = {
  MAX_ID_LEN,
  MAX_ROOMS,
  MAX_LINKS,
  MAX_HISTORY,
  tokens,
  parseInteger,
  inRange,
  validFlag,
  validId,
};
