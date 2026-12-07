"use strict";

const INT_LIMIT = 1000000000;
const ID_CHARS = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  // Convert one non-blank line into a command and unique key/value args.
  const text = String(line || "").trim();
  if (text.length === 0) {
    return null;
  }
  const words = text.split(/\s+/);
  const command = words[0];
  if (!/^[A-Z0-9_]+$/.test(command)) {
    throw new LexError("SYNTAX");
  }
  const args = Object.create(null);
  for (const word of words.slice(1)) {
    const marker = word.indexOf("=");
    if (marker <= 0 || marker !== word.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = word.slice(0, marker);
    const value = word.slice(marker + 1);
    if (!/^[A-Za-z0-9_]+$/.test(key) || value.length === 0) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function decodeInt(text) {
  // Strict bounded decimal decoding keeps every language on the same scale.
  const raw = String(text || "");
  if (!/^-?[0-9]+$/.test(raw)) {
    throw new LexError("ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || Math.abs(value) > INT_LIMIT) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeId(text, maximum = 16) {
  const value = String(text || "");
  if (value.length === 0 || value.length > maximum || !ID_CHARS.test(value)) {
    throw new LexError("ARG");
  }
  return value;
}

function requireKeys(parsed, required, optional = []) {
  // Reject missing, unknown, or duplicate-ish key sets before execution.
  const allowed = new Set(required.concat(optional));
  const present = Object.keys(parsed.args);
  if (present.length !== new Set(present).size) {
    throw new LexError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(parsed.args, key)) {
      throw new LexError("SYNTAX");
    }
  }
  for (const key of present) {
    if (!allowed.has(key)) {
      throw new LexError("SYNTAX");
    }
  }
}

module.exports = { LexError, parseLine, decodeInt, decodeId, requireKeys };
