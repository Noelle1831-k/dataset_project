"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseArgs(tokens) {
  const args = Object.create(null);
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (key.length === 0 || value.length === 0 || Object.hasOwn(args, key)) {
      throw new ProtocolError("ARG");
    }
    args[key] = value;
  }
  return args;
}

function validName(value, limit = 12) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9][A-Za-z0-9_-]*$/.test(value);
}

function decodeInt(args, key, required = false) {
  if (!Object.hasOwn(args, key)) {
    if (required) {
      throw new ProtocolError("ARG");
    }
    return null;
  }
  const text = args[key];
  if (!/^[+-]?[0-9]+$/.test(text)) {
    throw new ProtocolError("TYPE");
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    throw new ProtocolError("DOMAIN");
  }
  return value;
}

function requireKeys(args, allowed, required) {
  const permit = Array.isArray(allowed) ? allowed : Object.keys(allowed);
  for (const key of Object.keys(args)) {
    if (!permit.includes(key)) {
      throw new ProtocolError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.hasOwn(args, key)) {
      throw new ProtocolError("ARG");
    }
  }
}

module.exports = { ProtocolError, tokenize, parseArgs, validName, decodeInt, requireKeys };
