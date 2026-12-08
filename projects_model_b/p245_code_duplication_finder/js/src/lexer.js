"use strict";

const NAME_RE = /^[a-z0-9][a-z0-9_.-]{0,31}$/;
const TOKEN_RE = /^[a-z0-9_]{1,16}$/;
const MAX_INT_TEXT = 12;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((word) => word.length > 0);
}

function readPairs(args, allowed, required) {
  const fields = {};
  for (const arg of args) {
    const split = arg.indexOf("=");
    if (split < 0) fail("ERR SYNTAX");
    const key = arg.slice(0, split);
    const value = arg.slice(split + 1);
    if (!allowed.includes(key)) fail("ERR SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) fail("ERR SYNTAX");
    fields[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) fail("ERR SYNTAX");
  }
  return fields;
}

function parseIntBounded(raw, low, high) {
  if (!raw || raw.length > MAX_INT_TEXT) fail("ERR ARG");
  const body = raw[0] === "-" ? raw.slice(1) : raw;
  if (!/^\d+$/.test(body)) fail("ERR ARG");
  const value = Number(raw);
  if (value < low || value > high) fail("ERR RANGE");
  return value;
}

function parseName(raw) {
  if (!NAME_RE.test(raw)) fail("ERR ARG");
  return raw;
}

function parseTokens(raw, maxCount) {
  if (!raw) fail("ERR RANGE");
  const parts = raw.split(",");
  if (parts.length > maxCount) fail("ERR RANGE");
  for (const part of parts) {
    if (!TOKEN_RE.test(part)) fail("ERR ARG");
  }
  return parts;
}

function parseOptional(fields, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) return fallback;
  return parseIntBounded(fields[key], low, high);
}

module.exports = {
  fail, tokenize, readPairs, parseIntBounded, parseName, parseTokens,
  parseOptional,
};
