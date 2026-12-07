"use strict";

const MAX_VALUE_LEN = 64;
const MAX_KEY_LEN = 16;
const INT_TEXT_LIMIT = 10;

function splitLine(rawLine) {
  const trimmed = rawLine.trim();
  if (trimmed.length === 0) {
    return { command: null, args: [] };
  }
  const tokens = trimmed.split(/\s+/);
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function isAsciiToken(value) {
  if (value.length === 0) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const code = value.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function validText(value, limit) {
  return isAsciiToken(value) && value.length <= limit;
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") ||
        equals === token.length - 1) {
      return { ok: false, error: "SYNTAX" };
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key.length > MAX_KEY_LEN || !/^[a-z_]+$/.test(key)) {
      return { ok: false, error: "SYNTAX" };
    }
    if (value.length > MAX_VALUE_LEN || !isAsciiToken(value)) {
      return { ok: false, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, error: "SYNTAX" };
    }
    pairs[key] = value;
  }
  return { ok: true, pairs };
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0 ||
      text.length > INT_TEXT_LIMIT) {
    return { ok: false, error: "RANGE" };
  }
  const start = text[0] === "-" ? 1 : 0;
  if (start === text.length) {
    return { ok: false, error: "SYNTAX" };
  }
  for (let index = start; index < text.length; index += 1) {
    const char = text[index];
    if (char < "0" || char > "9") {
      return { ok: false, error: "SYNTAX" };
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { ok: false, error: "RANGE" };
  }
  return { ok: true, value };
}

function lowerToken(value) {
  return value.toLowerCase();
}

module.exports = {
  splitLine, validText, decodePairs, decodeInt, lowerToken,
};
