"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const ID_RE = /^[A-Za-z0-9_.-]+$/;
const CMD_RE = /^[A-Z][A-Z]*$/;
const MAX_ID_LEN = 24;

function tokenize(line) {
  // Split a raw line into a command word plus a null-prototype key map.
  const trimmed = line.trim();
  const parts = trimmed === "" ? [] : trimmed.split(/\s+/);
  if (parts.length === 0) {
    throw new LexError("BAD_SYNTAX");
  }
  const head = parts[0];
  if (head.includes("=") || !CMD_RE.test(head)) {
    throw new LexError("BAD_SYNTAX");
  }
  const args = Object.create(null);
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    const eq = part.indexOf("=");
    if (eq < 0) {
      throw new LexError("BAD_SYNTAX");
    }
    const key = part.slice(0, eq);
    const value = part.slice(eq + 1);
    if (key === "" || value === "" || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("BAD_SYNTAX");
    }
    args[key] = value;
  }
  return { command: head, args };
}

function decodeInt(value, low, high) {
  // Decode a sign-free decimal token within an inclusive range.
  if (value === "" || !/^[0-9]+$/.test(value)) {
    throw new LexError("BAD_ARG");
  }
  if (value.length > 12) {
    throw new LexError("RANGE");
  }
  const number = parseInt(value, 10);
  if (number < low || number > high) {
    throw new LexError("RANGE");
  }
  return number;
}

function decodeId(value) {
  // Validate an athlete identifier or display name token.
  if (value === "" || value.length > MAX_ID_LEN || !ID_RE.test(value)) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function decodeChoice(value, allowed) {
  // Match a token against a fixed lowercase domain vocabulary.
  if (!allowed.includes(value)) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function checkKeys(args, allowed) {
  // Reject any token key the command does not understand.
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("BAD_ARG");
    }
  }
}

function requireKey(args, key) {
  // Return a mandatory token value or raise BAD_ARG.
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw new LexError("BAD_ARG");
  }
  return args[key];
}

function optional(args, key) {
  // Return an optional token value or undefined.
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return undefined;
  }
  return args[key];
}

module.exports = {
  LexError,
  tokenize,
  decodeInt,
  decodeId,
  decodeChoice,
  checkKeys,
  requireKey,
  optional,
};
