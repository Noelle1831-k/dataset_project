"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function allDigits(text) {
  if (text.length === 0) return false;
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) return false;
  }
  return true;
}

function parseIntValue(text, low, high) {
  let body = text;
  let sign = 1;
  if (body.startsWith("-")) {
    sign = -1;
    body = body.slice(1);
  }
  if (!allDigits(body)) return { ok: false, code: "ARG" };
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { ok: false, code: "RANGE" };
  }
  return { ok: true, value };
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  const names = new Set(allowed);
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals < 0) return { ok: false, code: "SYNTAX" };
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key.length === 0 || value.length === 0) return { ok: false, code: "ARG" };
    if (!names.has(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, code: "ARG" };
    }
    pairs[key] = value;
  }
  return { ok: true, pairs };
}

function parseEnum(text, choices) {
  const value = text.toLowerCase();
  return choices.has(value)
    ? { ok: true, value }
    : { ok: false, code: "ARG" };
}

module.exports = { tokenize, parseIntValue, parsePairs, parseEnum };
