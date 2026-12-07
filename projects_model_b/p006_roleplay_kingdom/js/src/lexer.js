"use strict";

const MAX_LEN = 32;
const ALLOWED = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validAtom(text, limit = MAX_LEN) {
  return typeof text === "string" && text.length > 0 &&
    text.length <= limit && ALLOWED.test(text);
}

function parseUint(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    throw new LexError("SYNTAX");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value > 2000000000) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return null;
  }
  const parts = stripped.split(/\s+/);
  const verb = parts[0];
  if (verb.includes("=") || !validAtom(verb, 16) || verb !== verb.toUpperCase()) {
    throw new LexError("SYNTAX");
  }
  const params = {};
  for (let i = 1; i < parts.length; i += 1) {
    const raw = parts[i];
    const first = raw.indexOf("=");
    if (first < 1 || first !== raw.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = raw.slice(0, first);
    const value = raw.slice(first + 1);
    if (!validAtom(key, 16) || !validAtom(value) || Object.hasOwn(params, key)) {
      throw new LexError("SYNTAX");
    }
    params[key] = value;
  }
  return { verb, params };
}

function expectKeys(params, required, optional = []) {
  for (const key of required) {
    if (!Object.hasOwn(params, key)) {
      throw new LexError("SYNTAX");
    }
  }
  for (const key of Object.keys(params)) {
    if (!required.includes(key) && !optional.includes(key)) {
      throw new LexError("SYNTAX");
    }
  }
}

module.exports = { LexError, validAtom, parseUint, tokenize, expectKeys };
