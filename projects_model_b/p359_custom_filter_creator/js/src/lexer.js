"use strict";

const MAX_TOKENS = 8;
const INT_MIN = -100;
const INT_MAX = 100;

const ERR_BAD_KEY = "BAD_KEY";
const ERR_BAD_INT = "BAD_INT";
const ERR_DUP = "DUP_KEY";

function tokenize(line) {
  // Split a raw stdin line into whitespace separated tokens.
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function splitPairs(tokens) {
  // Turn `key=value` tokens into an ordered [key, value] list.
  const pairs = [];
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    if (token === "") {
      continue;
    }
    const pos = token.indexOf("=");
    if (pos <= 0 || pos === token.length - 1) {
      return { pairs: null, err: ERR_BAD_KEY };
    }
    const key = token.slice(0, pos).toLowerCase();
    const value = token.slice(pos + 1);
    for (const [prevKey] of pairs) {
      if (prevKey === key) {
        return { pairs: null, err: ERR_DUP };
      }
    }
    pairs.push([key, value]);
  }
  if (pairs.length > MAX_TOKENS) {
    return { pairs: null, err: "TOO_MANY_TOKENS" };
  }
  return { pairs, err: null };
}

function decodeInt(raw) {
  // Strict base-10 integer decode; rejects float noise and padding.
  if (raw === undefined || raw === null || raw === "") {
    return { value: null, err: ERR_BAD_INT };
  }
  let sign = 1;
  let body = raw;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body === "") {
    return { value: null, err: ERR_BAD_INT };
  }
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return { value: null, err: ERR_BAD_INT };
    }
  }
  const magnitude = parseInt(body, 10);
  const value = sign * magnitude;
  if (value < -999999 || value > 999999) {
    return { value: null, err: ERR_BAD_INT };
  }
  return { value, err: null };
}

function decodeBounded(raw, low, high) {
  // Decode an integer and enforce an inclusive range.
  const decoded = decodeInt(raw);
  if (decoded.err !== null) {
    return decoded;
  }
  if (decoded.value < low || decoded.value > high) {
    return { value: null, err: "RANGE" };
  }
  return decoded;
}

function decodeWord(raw, allowed) {
  // Decode a canonical single-word enum token (case insensitive).
  if (raw === undefined || raw === null || raw === "") {
    return { value: null, err: ERR_BAD_KEY };
  }
  const upper = raw.toUpperCase();
  if (!allowed.includes(upper)) {
    return { value: null, err: "BAD_VALUE" };
  }
  return { value: upper, err: null };
}

module.exports = {
  MAX_TOKENS,
  INT_MIN,
  INT_MAX,
  tokenize,
  splitPairs,
  decodeInt,
  decodeBounded,
  decodeWord,
};
