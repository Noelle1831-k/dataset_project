"use strict";

const ROLES = ["vanguard", "ranger", "medic"];
const NAME_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^[+-]?[0-9]+$/;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return null;
  }
  return text.split(/\s+/);
}

function splitFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const mark = token.indexOf("=");
    if (mark < 1 || mark === token.length - 1) {
      fail("SYNTAX");
    }
    const key = token.slice(0, mark).toLowerCase();
    const value = token.slice(mark + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      fail("DUPLICATE");
    }
    fields[key] = value;
  }
  return fields;
}

function requireKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      fail("UNKNOWN");
    }
  }
}

function decodeInt(fields, key, low, high, required = true, fallback = 0) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      fail("MISSING");
    }
    return fallback;
  }
  const raw = fields[key];
  if (!INT_RE.test(raw)) {
    fail("VALUE");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    fail("VALUE");
  }
  return value;
}

function decodeText(fields, key, limit, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      fail("MISSING");
    }
    return "";
  }
  const value = fields[key];
  if (value.length < 1 || value.length > limit || !NAME_RE.test(value)) {
    fail("VALUE");
  }
  return value;
}

function decodeId(fields, key = "id", required = true) {
  return decodeText(fields, key, 16, required);
}

function decodeRole(fields, key = "role", required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      fail("MISSING");
    }
    return "vanguard";
  }
  const value = fields[key].toLowerCase();
  if (!ROLES.includes(value)) {
    fail("VALUE");
  }
  return value;
}

module.exports = {
  ROLES,
  fail,
  tokenize,
  splitFields,
  requireKeys,
  decodeInt,
  decodeText,
  decodeId,
  decodeRole,
};
