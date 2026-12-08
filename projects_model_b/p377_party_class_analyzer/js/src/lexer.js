"use strict";

const ID_PATTERN = /^[A-Za-z0-9_]+$/;
const MAX_ID_LEN = 16;

function tokenize(raw) {
  // Collapse arbitrary whitespace, ignore empty lines entirely.
  const text = String(raw).trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parsePairs(tokens, allowed) {
  // Decode key=value tokens into a plain object; reject duplicates.
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      return { ok: false, error: "SYNTAX", pairs: {} };
    }
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (key === "" || value === "") {
      return { ok: false, error: "SYNTAX", pairs: {} };
    }
    if (!allowed.has(key)) {
      return { ok: false, error: "BAD_ARG", pairs: {} };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, error: "BAD_ARG", pairs: {} };
    }
    pairs[key] = value;
  }
  return { ok: true, error: null, pairs };
}

function decodeInt(text, low, high) {
  // Strict base-10 digits only; no parseInt coercion of "12x".
  if (text === undefined || text === null || text === "") {
    return null;
  }
  const negative = text.charAt(0) === "-";
  const body = negative ? text.slice(1) : text;
  if (body === "" || body.length > 4) {
    return null;
  }
  for (const char of body) {
    if (char < "0" || char > "9") {
      return null;
    }
  }
  if (body.length > 1 && body.charAt(0) === "0") {
    return null;
  }
  let value = parseInt(body, 10);
  if (negative) {
    if (body !== "0" && low >= 0) {
      return null;
    }
    value = -value;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  return ID_PATTERN.test(text);
}

module.exports = { tokenize, splitCommand, parsePairs, decodeInt, validId };
