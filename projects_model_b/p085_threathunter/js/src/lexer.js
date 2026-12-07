"use strict";

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.split(/\s+/).filter((token) => token.length > 0);
}

function parseArgs(tokens) {
  const args = Object.create(null);
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0 || at !== token.lastIndexOf("=")) {
      throw new InputError("SYNTAX");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new InputError("BAD_ARG");
    }
    args[key] = value;
  }
  return args;
}

function decodeInt(raw) {
  if (!raw) {
    throw new InputError("BAD_ARG");
  }
  for (const char of raw) {
    if (char < "0" || char > "9") {
      throw new InputError("BAD_ARG");
    }
  }
  return Number(raw);
}

function bounded(value, low, high) {
  if (value < low || value > high) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

function isAlnum(char) {
  return (char >= "a" && char <= "z") ||
    (char >= "A" && char <= "Z") ||
    (char >= "0" && char <= "9");
}

function decodeId(raw) {
  if (!raw || raw.length > 24) {
    throw new InputError("BAD_ARG");
  }
  for (const char of raw) {
    if (!isAlnum(char) && char !== "_" && char !== "-") {
      throw new InputError("BAD_ARG");
    }
  }
  return raw;
}

function decodeText(raw) {
  if (!raw || raw.length > 32) {
    throw new InputError("BAD_ARG");
  }
  for (const char of raw) {
    if (!isAlnum(char) && !"-_.:/@".includes(char)) {
      throw new InputError("BAD_ARG");
    }
  }
  return raw;
}

function requireArg(args, key) {
  const value = args[key];
  if (value === undefined) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

function ensureKnown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      throw new InputError("BAD_ARG");
    }
  }
}

module.exports = {
  InputError, tokenize, parseArgs, decodeInt, bounded, decodeId,
  decodeText, requireArg, ensureKnown,
};
