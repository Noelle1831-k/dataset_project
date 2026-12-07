"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(raw) {
  const text = String(raw).trim();
  if (!text || text.startsWith("#")) return null;
  if (text.length > 1600) throw new CommandError("SYNTAX");
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    const splitAt = part.indexOf("=");
    if (splitAt < 0 || part.indexOf("=", splitAt + 1) >= 0) throw new CommandError("SYNTAX");
    const key = part.slice(0, splitAt).toLowerCase();
    const value = part.slice(splitAt + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CommandError("SYNTAX");
    }
    args[key] = value;
  }
  if (Object.keys(args).length > 10) throw new CommandError("ARG");
  return { command, args };
}

function parseIntStrict(value) {
  if (!value || !/^-?[0-9]+$/.test(value)) throw new CommandError("ARG");
  const body = value.startsWith("-") ? value.slice(1) : value;
  if (!body || (body.length > 1 && body[0] === "0")) throw new CommandError("ARG");
  const number = Number(value);
  if (!Number.isSafeInteger(number) || Math.abs(number) > 1e12) throw new CommandError("RANGE");
  return number;
}

function requireArg(args, key) {
  if (args[key] === undefined) throw new CommandError("ARG");
  return args[key];
}

function validateId(value, prefix) {
  if (!value || value.length > 24 || !value.startsWith(prefix)) throw new CommandError("ARG");
  const tail = value.slice(1);
  if (!tail) throw new CommandError("ARG");
  for (const ch of tail.toUpperCase()) {
    if (!"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-".includes(ch)) throw new CommandError("ARG");
  }
  return value.toUpperCase();
}

function validateWord(args, key, fallback = null, limit = 48) {
  const value = args[key] === undefined ? fallback : args[key];
  if (value === null || value === undefined || value.length < 1 || value.length > limit || /\s/.test(value)) {
    throw new CommandError("ARG");
  }
  return value;
}

function within(value, low, high) {
  if (value < low || value > high) throw new CommandError("RANGE");
  return value;
}

module.exports = { CommandError, parseLine, parseIntStrict, requireArg, validateId, validateWord, within };
