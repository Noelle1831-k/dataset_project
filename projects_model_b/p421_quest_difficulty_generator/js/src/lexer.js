"use strict";
// Line tokenization and typed field decoding for the quest protocol.

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const INT_RE = /^[+-]?[0-9]+$/;

function reject(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) return [];
  return text.split(/\s+/);
}

function parseFields(tokens) {
  const fields = {};
  let index = 0;
  while (index < tokens.length) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals !== token.lastIndexOf("=")) reject("SYNTAX");
    if (equals <= 0 || equals === token.length - 1) reject("SYNTAX");
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!KEY_RE.test(key) || Object.hasOwn(fields, key)) reject("SYNTAX");
    fields[key] = value;
    index += 1;
  }
  return fields;
}

function parseIntValue(raw, low, high) {
  if (!INT_RE.test(raw)) reject("BAD_ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) reject("BAD_ARG");
  return value;
}

function parseId(raw) {
  if (!ID_RE.test(raw)) reject("BAD_ARG");
  return raw;
}

function intField(fields, key, low, high, fallback) {
  if (!Object.hasOwn(fields, key)) return fallback;
  return parseIntValue(fields[key], low, high);
}

function requireKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) reject("SYNTAX");
  }
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return null;
  return { command: tokens[0], fields: parseFields(tokens.slice(1)) };
}

module.exports = { reject, intField, parseId, parseLine, requireKeys };
