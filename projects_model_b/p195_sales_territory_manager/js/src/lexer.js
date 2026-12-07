"use strict";

// Token decoding and ASCII protocol validation shared by every handler.
const MAX_INT = 100000000;
const STATUS_VALUES = ["active", "inactive"];
const SORT_VALUES = ["id", "potential", "target", "actual", "score"];
const ORDER_VALUES = ["asc", "desc"];

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseUint(token) {
  if (!token || token.length > 12 || !/^[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) && value >= 0 && value <= MAX_INT ? value : null;
}

function validIdent(token) {
  return /^[A-Za-z0-9_-]{1,16}$/.test(token);
}

function validName(token) {
  return /^[A-Za-z0-9_-]{1,24}$/.test(token);
}

function normalizeRegion(token) {
  if (!/^[A-Za-z0-9-]{2,8}$/.test(token)) {
    return null;
  }
  return token.toUpperCase();
}

function parseKV(token) {
  const pieces = token.split("=");
  if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
    return null;
  }
  return { key: pieces[0].toLowerCase(), value: pieces[1] };
}

function parseEnum(token, allowed) {
  const value = token.toLowerCase();
  return allowed.includes(value) ? value : null;
}

module.exports = {
  MAX_INT,
  STATUS_VALUES,
  SORT_VALUES,
  ORDER_VALUES,
  splitTokens,
  parseUint,
  validIdent,
  validName,
  normalizeRegion,
  parseKV,
  parseEnum,
};
