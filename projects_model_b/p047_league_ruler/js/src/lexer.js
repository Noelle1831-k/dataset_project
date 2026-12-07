"use strict";

// Token decoding and bounded argument validation for the league protocol.

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new ProtocolError(code);
}

const INT_RE = /^-?[0-9]+$/;
const IDENT_RE = /^[A-Za-z0-9_-]+$/;
const KEY_RE = /^[a-z_]+$/;

function parseCommand(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 0 || tokens[0] === "") {
    fail("SYNTAX");
  }
  if (tokens.length > 10) {
    fail("SYNTAX");
  }
  const command = tokens[0];
  if (!/^[A-Z]+$/.test(command)) {
    fail("SYNTAX");
  }
  const params = Object.create(null);
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      fail("SYNTAX");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (KEY_RE.test(key) === false || key !== key.toLowerCase()) {
      fail("SYNTAX");
    }
    if (params[key] !== undefined) {
      fail("SYNTAX");
    }
    params[key] = value;
  }
  return { command, params };
}

function ensureKeys(params, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of required) {
    if (params[key] === undefined) {
      fail("ARG");
    }
  }
  for (const key of Object.keys(params)) {
    if (allowed.has(key) === false) {
      fail("SYNTAX");
    }
  }
}

function requireInt(params, key, low, high) {
  const raw = params[key];
  if (raw === undefined) {
    fail("ARG");
  }
  if (INT_RE.test(raw) === false) {
    fail("ARG");
  }
  const digits = raw.startsWith("-") ? raw.slice(1) : raw;
  if (digits.length > 12) {
    fail("BOUNDS");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    fail("BOUNDS");
  }
  return value;
}

function requireIdent(params, key, maxLen) {
  const value = params[key];
  if (value === undefined) {
    fail("ARG");
  }
  if (IDENT_RE.test(value) === false) {
    fail("ARG");
  }
  if (value.length > maxLen) {
    fail("BOUNDS");
  }
  return value;
}

module.exports = {
  ProtocolError,
  fail,
  parseCommand,
  ensureKeys,
  requireInt,
  requireIdent,
};
