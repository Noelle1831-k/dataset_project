"use strict";

const TOKEN_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^-?[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const text = line.trim();
  if (!text) {
    return { verb: "", fields: {}, error: null };
  }
  const parts = text.split(/\s+/);
  const verb = parts[0].toUpperCase();
  if (!TOKEN_RE.test(parts[0])) {
    return { verb: "", fields: {}, error: "SYNTAX" };
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const split = part.indexOf("=");
    if (split <= 0 || split === part.length - 1) {
      return { verb: "", fields: {}, error: "SYNTAX" };
    }
    const key = part.slice(0, split);
    const value = part.slice(split + 1);
    if (!TOKEN_RE.test(key) || !TOKEN_RE.test(value)) {
      return { verb: "", fields: {}, error: "SYNTAX" };
    }
    const lower = key.toLowerCase();
    if (Object.prototype.hasOwnProperty.call(fields, lower)) {
      return { verb: "", fields: {}, error: "ARG" };
    }
    fields[lower] = value;
  }
  return { verb, fields, error: null };
}

function decodeInt(raw, low, high) {
  if (!INT_RE.test(raw)) {
    throw new LexError("SYNTAX");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("DOMAIN");
  }
  return value;
}

function decodeId(raw) {
  if (!TOKEN_RE.test(raw) || raw.length > 12) {
    throw new LexError("SYNTAX");
  }
  return raw.toUpperCase();
}

function requireKeys(fields, required) {
  const actual = Object.keys(fields).sort();
  const wanted = required.slice().sort();
  if (actual.length !== wanted.length || actual.some((key, index) => key !== wanted[index])) {
    throw new LexError("ARG");
  }
  return required.map((name) => fields[name]);
}

function optionalKeys(fields, allowed) {
  const permitted = new Set(allowed);
  for (const key of Object.keys(fields)) {
    if (!permitted.has(key)) {
      throw new LexError("ARG");
    }
  }
  return fields;
}

module.exports = { LexError, parseLine, decodeInt, decodeId, requireKeys, optionalKeys };
