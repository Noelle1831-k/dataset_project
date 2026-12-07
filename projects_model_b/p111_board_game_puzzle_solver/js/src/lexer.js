"use strict";

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(text) {
  const stripped = text.trim();
  if (!stripped || stripped.startsWith("#")) {
    return undefined;
  }
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const splitAt = token.indexOf("=");
    if (splitAt < 0) {
      throw new InputError("SYNTAX");
    }
    const key = token.slice(0, splitAt).toLowerCase();
    const value = token.slice(splitAt + 1);
    if (!key || !value || key in args || !/^[a-z0-9_]+$/.test(key)) {
      throw new InputError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireExact(args, required) {
  if (Object.keys(args).length !== required.length) {
    throw new InputError("SYNTAX");
  }
  for (const key of required) {
    if (!(key in args)) {
      throw new InputError("SYNTAX");
    }
  }
}

function rejectArgs(args) {
  if (Object.keys(args).length) {
    throw new InputError("SYNTAX");
  }
}

function parseIntStrict(text, low, high) {
  if (!text || text.length > 12 || !/^[+-]?[0-9]+$/.test(text)) {
    throw new InputError("SYNTAX");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("BOUNDS");
  }
  return value;
}

function intArg(args, key, low, high) {
  if (!(key in args)) {
    throw new InputError("SYNTAX");
  }
  return parseIntStrict(args[key], low, high);
}

function validId(text) {
  return /^[A-Za-z0-9_-]{1,16}$/.test(text);
}

function idArg(args, key = "id") {
  const value = args[key];
  if (typeof value !== "string" || !validId(value)) {
    throw new InputError("BOUNDS");
  }
  return value;
}

function parseKind(text) {
  const kind = text.toUpperCase();
  if (!["TILE", "BONUS", "TRAP"].includes(kind)) {
    throw new InputError("BOUNDS");
  }
  return kind;
}

function parseStatus(text) {
  const status = text.toUpperCase();
  if (!["STAGED", "PLAYED", "ANY"].includes(status)) {
    throw new InputError("BOUNDS");
  }
  return status;
}

module.exports = {
  InputError,
  parseLine,
  requireExact,
  rejectArgs,
  parseIntStrict,
  intArg,
  validId,
  idArg,
  parseKind,
  parseStatus,
};
