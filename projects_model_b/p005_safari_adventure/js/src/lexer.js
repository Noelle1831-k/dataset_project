"use strict";

const DIGITS = /^[0-9]+$/;

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(raw) {
  const trimmed = raw.trim();
  if (trimmed.length === 0) return null;
  const tokens = trimmed.split(/\s+/);
  const command = tokens[0].toUpperCase();
  const args = Object.create(null);
  const positionals = [];
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const splitAt = token.indexOf("=");
    if (splitAt >= 0) {
      const key = token.slice(0, splitAt).toLowerCase();
      const value = token.slice(splitAt + 1);
      if (key.length === 0 || value.length === 0 || !/^[\x00-\x7F]+$/.test(key)) {
        throw new InputError("SYNTAX");
      }
      if (Object.prototype.hasOwnProperty.call(args, key)) {
        throw new InputError("SYNTAX");
      }
      args[key] = value;
    } else {
      positionals.push(token.toUpperCase());
    }
  }
  return { command, args, positionals };
}

function ensureKeys(args, allowed) {
  const names = Object.keys(args);
  for (let index = 0; index < names.length; index += 1) {
    if (!allowed.includes(names[index])) throw new InputError("BAD_ARG");
  }
}

function tokenArg(args, key, options = {}) {
  const required = options.required !== false;
  const fallback = options.defaultValue || "";
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new InputError("BAD_ARG");
    return fallback;
  }
  const raw = args[key];
  if (!raw) throw new InputError("BAD_ARG");
  return raw.toUpperCase();
}

function intArg(args, key, options = {}) {
  const required = options.required !== false;
  const fallback = options.defaultValue || 0;
  const lo = options.lo === undefined ? 0 : options.lo;
  const hi = options.hi === undefined ? null : options.hi;
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new InputError("BAD_ARG");
    return fallback;
  }
  const raw = args[key];
  if (!DIGITS.test(raw)) throw new InputError("BAD_ARG");
  const value = Number(raw);
  if (value < lo || (hi !== null && value > hi)) throw new InputError("BAD_ARG");
  return value;
}

module.exports = { InputError, parseLine, ensureKeys, tokenArg, intArg };
