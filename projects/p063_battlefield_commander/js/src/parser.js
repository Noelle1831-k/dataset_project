"use strict";

const KINDS = ["INF", "CAV", "ARC"];
const SECTORS = 9;

function fail(code) {
  return "ERR " + code;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = String(token).trim();
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  if (token === undefined || !/^[a-z][a-z0-9_]{0,15}$/.test(token)) {
    return null;
  }
  return token;
}

function parseKind(token) {
  if (KINDS.indexOf(token) >= 0) {
    return token;
  }
  return null;
}

function parseSector(token) {
  return parseInteger(token, 0, SECTORS - 1);
}

function expectCount(tokens, count) {
  return tokens.length === count;
}

module.exports = {
  KINDS, SECTORS, fail, tokenize, parseInteger, parseId,
  parseKind, parseSector, expectCount
};
