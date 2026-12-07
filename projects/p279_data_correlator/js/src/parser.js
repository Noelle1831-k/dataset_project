"use strict";

const MAX_COORD = 100;
const MAX_NAME = 24;

const ERR = {
  SYNTAX: "ERR SYNTAX",
  ARG: "ERR ARG",
  EXISTS: "ERR EXISTS",
  NO_DS: "ERR NO_DS",
  FULL: "ERR FULL",
  RANGE: "ERR RANGE",
  SMALL: "ERR SMALL",
  DEGENERATE: "ERR DEGENERATE",
  EMPTY: "ERR EMPTY",
  LIMIT: "ERR LIMIT",
  UNKNOWN: "ERR UNKNOWN",
};

function tokenize(line) {
  const parts = line.split(" ");
  const toks = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] !== "") {
      toks.push(parts[i]);
    }
  }
  return toks;
}

function parseNumber(text) {
  if (text === undefined || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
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
  return sign * parseInt(body, 10);
}

function parseCoord(text) {
  const value = parseNumber(text);
  if (value === null || value < -MAX_COORD || value > MAX_COORD) {
    return null;
  }
  return value;
}

function parsePositive(text, lo, hi) {
  const value = parseNumber(text);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0 || text.length > MAX_NAME) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const low = ch >= "a" && ch <= "z";
    const up = ch >= "A" && ch <= "Z";
    const dig = ch >= "0" && ch <= "9";
    if (!(low || up || dig || ch === "_")) {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_COORD,
  MAX_NAME,
  ERR,
  tokenize,
  parseNumber,
  parseCoord,
  parsePositive,
  validName,
};
