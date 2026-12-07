"use strict";

const VALID_MODES = ["FULL", "INCR"];
const ID_MAX = 24;
const TARGET_MAX = 32;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return null;
  }
  return { verb: parts[0].toUpperCase(), rawArgs: parts.slice(1) };
}

function isValidId(value) {
  return typeof value === "string" && value.length >= 1 &&
    value.length <= ID_MAX && /^[A-Za-z0-9_-]+$/.test(value);
}

function isValidTarget(value) {
  return typeof value === "string" && value.length >= 1 &&
    value.length <= TARGET_MAX && /^[A-Za-z0-9._\-\/]+$/.test(value);
}

function decodeInt(value) {
  const sign = value[0] === "+" || value[0] === "-" ? value[0] : "";
  const body = sign ? value.slice(1) : value;
  if (body.length === 0 || body.length > 9 || !/^[0-9]+$/.test(body)) {
    throw new LexError("BAD_INT");
  }
  const number = parseInt(body, 10);
  return sign === "-" ? -number : number;
}

function decodeBounded(value, low, high) {
  const number = decodeInt(value);
  if (number < low || number > high) {
    throw new LexError("RANGE");
  }
  return number;
}

function splitArgs(rawArgs) {
  const args = {};
  for (const item of rawArgs) {
    const eq = item.indexOf("=");
    if (eq < 0) {
      throw new LexError("SYNTAX");
    }
    const key = item.slice(0, eq);
    const value = item.slice(eq + 1);
    if (key === "" || value === "" || !/^[a-z]+$/.test(key)) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("DUP_ARG");
    }
    args[key] = value;
  }
  return args;
}

function checkKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("UNKNOWN_ARG");
    }
  }
}

function requireArg(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw new LexError("MISSING_ARG");
  }
  return args[key];
}

module.exports = {
  VALID_MODES,
  ID_MAX,
  TARGET_MAX,
  LexError,
  tokenize,
  isValidId,
  isValidTarget,
  decodeInt,
  decodeBounded,
  splitArgs,
  checkKeys,
  requireArg,
};
