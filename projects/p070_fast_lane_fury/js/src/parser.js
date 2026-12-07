"use strict";

const ID_LIMIT = 16;
const NAME_LIMIT = 20;
const TRACK_LIMIT = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAsciiAlnum(ch) {
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return ch >= "a" && ch <= "z";
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validToken(text, limit) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isAsciiAlnum(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseTrack(text) {
  if (!validToken(text, TRACK_LIMIT)) {
    return null;
  }
  return text.toUpperCase();
}

module.exports = {
  ID_LIMIT,
  NAME_LIMIT,
  TRACK_LIMIT,
  tokenize,
  isAsciiAlnum,
  parseInteger,
  parseRange,
  validToken,
  parseTrack
};
