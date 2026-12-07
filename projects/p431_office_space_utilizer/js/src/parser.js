"use strict";

const MAX_NAME = 16;
const ERR_ARG = "ERR ARG";
const ERR_ID = "ERR ID";
const ERR_RANGE = "ERR RANGE";

function isDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isAlphaNum(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 48 && code <= 57) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  return code >= 97 && code <= 122;
}

function tokenize(line) {
  const parts = [];
  const chunks = line.split(/\s+/);
  for (let i = 0; i < chunks.length; i += 1) {
    if (chunks[i].length > 0) {
      parts.push(chunks[i]);
    }
  }
  return parts;
}

function validName(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_NAME) {
    return false;
  }
  if (!isAlphaNum(text[0])) {
    return false;
  }
  let pos = 1;
  while (pos < text.length) {
    const ch = text[pos];
    if (isAlphaNum(ch) || ch === "_" || ch === "-") {
      pos += 1;
      continue;
    }
    return false;
  }
  return true;
}

function parsePositiveInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0 || text.length > 9) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isDigit(text[i])) {
      return null;
    }
  }
  if (text.length > 1 && text[0] === "0") {
    return null;
  }
  const value = Number(text);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseRoomArgs(parts) {
  if (parts.length !== 5) {
    return { room: null, err: ERR_ARG };
  }
  if (!validName(parts[1]) || !validName(parts[2])) {
    return { room: null, err: ERR_ID };
  }
  const capacity = parsePositiveInt(parts[3], 1, 100000);
  if (capacity === null) {
    return { room: null, err: ERR_RANGE };
  }
  const area = parsePositiveInt(parts[4], 1, 1000000);
  if (area === null) {
    return { room: null, err: ERR_RANGE };
  }
  return { room: { id: parts[1], zone: parts[2], capacity, area }, err: null };
}

function parseOccArgs(parts) {
  if (parts.length !== 3) {
    return { id: null, occupants: null, err: ERR_ARG };
  }
  if (!validName(parts[1])) {
    return { id: null, occupants: null, err: ERR_ID };
  }
  const occupants = parsePositiveInt(parts[2], 0, 100000);
  if (occupants === null) {
    return { id: null, occupants: null, err: ERR_RANGE };
  }
  return { id: parts[1], occupants, err: null };
}

function parseIdArgs(parts, expect) {
  if (parts.length !== expect) {
    return { id: null, err: ERR_ARG };
  }
  if (!validName(parts[1])) {
    return { id: null, err: ERR_ID };
  }
  return { id: parts[1], err: null };
}

module.exports = {
  MAX_NAME,
  ERR_ARG,
  ERR_ID,
  ERR_RANGE,
  tokenize,
  validName,
  parsePositiveInt,
  parseRoomArgs,
  parseOccArgs,
  parseIdArgs,
};
