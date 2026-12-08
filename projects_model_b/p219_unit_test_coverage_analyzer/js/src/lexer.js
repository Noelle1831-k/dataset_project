"use strict";

const MAX_TOKEN_LEN = 220;
const MAX_ID_LEN = 64;
const INT64_MAX = 9223372036854775807;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function isIdent(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function decodeInt(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 19) {
    throw fail("BAD_NUMBER");
  }
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    throw fail("BAD_NUMBER");
  }
  const value = Number(token);
  if (!Number.isFinite(value) || value > INT64_MAX || value < -INT64_MAX - 1) {
    throw fail("BAD_NUMBER");
  }
  return value;
}

function decodePositive(token) {
  const value = decodeInt(token);
  if (value <= 0) {
    throw fail("RANGE");
  }
  return value;
}

function decodeNonnegative(token) {
  const value = decodeInt(token);
  if (value < 0) {
    throw fail("RANGE");
  }
  return value;
}

function parseKeyValue(token) {
  const pieces = token.split("=");
  if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
    throw fail("SYNTAX");
  }
  return { key: pieces[0].toLowerCase(), value: pieces[1] };
}

function validatePath(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > MAX_TOKEN_LEN) {
    throw fail("SYNTAX");
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code === 127) {
      throw fail("SYNTAX");
    }
  }
  return token;
}

module.exports = {
  splitTokens,
  isIdent,
  decodeInt,
  decodePositive,
  decodeNonnegative,
  parseKeyValue,
  validatePath,
};
