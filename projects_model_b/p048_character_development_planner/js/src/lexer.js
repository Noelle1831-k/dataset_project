"use strict";

const MAX_FIELDS = 8;
const WORD_RE = /^[A-Za-z0-9_-]+$/;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function splitArgv(line) {
  const parts = line
    .trim()
    .split(/\s+/)
    .filter((piece) => piece.length > 0);
  if (parts.length === 0) {
    return fail("SYNTAX");
  }
  return { head: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodeFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0 || at !== token.lastIndexOf("=")) {
      return fail("SYNTAX");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value) {
      return fail("SYNTAX");
    }
    const name = key.toUpperCase();
    if (Object.prototype.hasOwnProperty.call(fields, name)) {
      return fail("SYNTAX");
    }
    fields[name] = value;
  }
  if (Object.keys(fields).length > MAX_FIELDS) {
    return fail("SYNTAX");
  }
  return fields;
}

function requireKeys(fields, allowed) {
  for (const name of Object.keys(fields)) {
    if (!allowed.includes(name)) {
      return fail("SYNTAX");
    }
  }
  return null;
}

function scanInt(raw) {
  const negative = raw.startsWith("-");
  const body = negative ? raw.slice(1) : raw;
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  let total = 0;
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
  }
  return negative ? -total : total;
}

function readInt(fields, key, low, high, options) {
  const opts = options || {};
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (opts.required === false) {
      return opts.default === undefined ? 0 : opts.default;
    }
    return fail("ARG_MISSING");
  }
  const value = scanInt(fields[key]);
  if (value === null) {
    return fail("BAD_INT");
  }
  if (value < low || value > high) {
    return fail("RANGE");
  }
  return value;
}

function readWord(fields, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fail("ARG_MISSING");
  }
  const raw = fields[key];
  if (raw.length < low || raw.length > high || !WORD_RE.test(raw)) {
    return fail("BAD_TEXT");
  }
  return raw;
}

function readEnum(fields, key, table, code) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fail("ARG_MISSING");
  }
  const raw = fields[key].toLowerCase();
  if (!table.includes(raw)) {
    return fail(code);
  }
  return raw;
}

module.exports = {
  fail,
  splitArgv,
  decodeFields,
  requireKeys,
  scanInt,
  readInt,
  readWord,
  readEnum,
};
