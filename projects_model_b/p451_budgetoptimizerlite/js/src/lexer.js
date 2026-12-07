"use strict";

const MAX_ID_LEN = 16;
const MIN_AMOUNT = 1;
const MAX_AMOUNT = 100000000;
const MAX_BPS = 100000;

const ARITY = {
  REGISTER: [2],
  SPEND: [2],
  ADJUST: [2],
  REMOVE: [1],
  ROLLBACK: [1],
  FILTER: [1, 2, 3],
  REPORT: [0],
  EXIT: [0],
  QUIT: [0],
};

const USAGE = {
  REGISTER: "REGISTER <id> <limit>",
  SPEND: "SPEND <id> <amount>",
  ADJUST: "ADJUST <id> <delta>",
  REMOVE: "REMOVE <id>",
  ROLLBACK: "ROLLBACK <steps>",
  FILTER: "FILTER <mode> [min_bps] [max_bps]",
  REPORT: "REPORT",
};

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIdentifier(token) {
  if (!token || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit && code !== 95) {
      return false;
    }
  }
  const first = token.charCodeAt(0);
  return (first >= 97 && first <= 122) || (first >= 48 && first <= 57);
}

function decodeInt(token, low, high) {
  if (!token) {
    return { ok: false, reason: "empty" };
  }
  const sign = token[0] === "+" || token[0] === "-";
  const body = sign ? token.slice(1) : token;
  if (body.length === 0) {
    return { ok: false, reason: "not-int" };
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, reason: "not-int" };
    }
  }
  if (body.length > 12) {
    return { ok: false, reason: "overflow" };
  }
  const value = parseInt(token, 10);
  if (value < low || value > high) {
    return { ok: false, reason: "range" };
  }
  return { ok: true, value };
}

function isKnown(head) {
  return Object.prototype.hasOwnProperty.call(ARITY, head);
}

function arityOk(head, nargs) {
  if (!isKnown(head)) {
    return false;
  }
  return ARITY[head].indexOf(nargs) >= 0;
}

module.exports = {
  MAX_ID_LEN,
  MIN_AMOUNT,
  MAX_AMOUNT,
  MAX_BPS,
  ARITY,
  USAGE,
  splitTokens,
  isIdentifier,
  decodeInt,
  isKnown,
  arityOk,
};
