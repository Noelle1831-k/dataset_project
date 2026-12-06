"use strict";

const MAX_TOKEN_LEN = 64;
const INT_DIGITS = 12;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  const parts = stripped.split(/\s+/);
  if (parts.length > 6) {
    return null;
  }
  for (const token of parts) {
    if (token.length > MAX_TOKEN_LEN) {
      return null;
    }
  }
  return parts;
}

function parseBoundedInt(token, low, high) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let body = token;
  let negative = false;
  if (token.charCodeAt(0) === 45) {
    negative = true;
    body = token.slice(1);
    if (body.length === 0) {
      return null;
    }
  }
  if (body.length > INT_DIGITS) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(body);
  const signed = negative ? -value : value;
  if (!Number.isInteger(signed) || signed < low || signed > high) {
    return null;
  }
  return signed;
}

function parseIdent(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 32) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!(lower || upper || digit || code === 95 || code === 45)) {
      return null;
    }
  }
  return token;
}

function arity(parts, expected) {
  if (parts === null || parts === undefined) {
    return false;
  }
  return parts.length === expected;
}

module.exports = { tokenize, parseBoundedInt, parseIdent, arity };
