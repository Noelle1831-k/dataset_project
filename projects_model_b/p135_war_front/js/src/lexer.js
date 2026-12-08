"use strict";

const MAX_UNITS = 4096;
const MAX_ID = 8;
const KINDS = ["INFANTRY", "ARMOR", "ARTILLERY", "RECON"];

function fail(code) {
  const err = new Error(code);
  err.code = code;
  return err;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function decodeUint(token, low, high) {
  if (!token || !/^[0-9]+$/.test(token) || token.length > 6) {
    throw fail("BAD_NUMBER");
  }
  const value = Number(token);
  if (value < low || value > high) {
    throw fail("BAD_NUMBER");
  }
  return value;
}

function isUpperDigit(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
}

function decodeId(token) {
  if (!token || token.length > MAX_ID || token === "-") {
    throw fail("BAD_ID");
  }
  for (const ch of token) {
    if (!isUpperDigit(ch) && ch !== "-") {
      throw fail("BAD_ID");
    }
  }
  return token;
}

function decodeFront(token) {
  if (!token || token.length > 6) {
    throw fail("BAD_FRONT");
  }
  for (const ch of token) {
    if (!isUpperDigit(ch)) {
      throw fail("BAD_FRONT");
    }
  }
  return token;
}

function decodeKind(token) {
  if (!KINDS.includes(token)) {
    throw fail("BAD_KIND");
  }
  return token;
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pos = token.indexOf("=");
    if (pos <= 0 || pos === token.length - 1) {
      throw fail("BAD_FILTER");
    }
    const key = token.slice(0, pos);
    const value = token.slice(pos + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw fail("BAD_FILTER");
    }
    pairs[key] = value;
  }
  return pairs;
}

module.exports = {
  MAX_UNITS, MAX_ID, KINDS, fail, tokenize, decodeUint, decodeId,
  decodeFront, decodeKind, decodePairs,
};
