"use strict";
// Line tokenizer, strict scalar decoding and protocol errors.
const ID_RE = /^[a-z0-9_]{1,12}$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const INT_RE = /^[+-]?[0-9]+$/;

class CommandError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail || "";
  }
}

function tokenizeLine(raw) {
  const text = raw.trim();
  if (!text || text.startsWith("#")) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new CommandError("BAD_ARG", "command");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    if ((part.match(/=/g) || []).length !== 1) {
      throw new CommandError("BAD_ARG", "pair");
    }
    const [key, value] = part.split("=");
    if (!KEY_RE.test(key) || value.length === 0) {
      throw new CommandError("BAD_ARG", "pair");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CommandError("BAD_ARG", "duplicate_key");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireKeys(args, allowed, required) {
  const keys = Object.keys(args);
  for (const key of keys) {
    if (!allowed.includes(key)) throw new CommandError("BAD_ARG", "unknown_key");
  }
  for (const key of required || []) {
    if (args[key] === undefined) throw new CommandError("BAD_ARG", "missing_key");
  }
}

function readInt(args, key, low, high, defaultValue) {
  if (args[key] === undefined) {
    if (defaultValue === undefined) throw new CommandError("BAD_ARG", "missing_" + key);
    return defaultValue;
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) throw new CommandError("BAD_ARG", key);
  const value = parseInt(raw, 10);
  if (value < low || value > high) throw new CommandError("BAD_ARG", key);
  return value;
}

function readText(args, key, defaultValue) {
  if (args[key] === undefined) {
    if (defaultValue === undefined) throw new CommandError("BAD_ARG", "missing_" + key);
    return defaultValue;
  }
  return args[key];
}

function validId(value) {
  return ID_RE.test(value);
}

module.exports = { CommandError, tokenizeLine, requireKeys, readInt, readText, validId };
