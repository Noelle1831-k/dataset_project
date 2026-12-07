"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") throw new LexError("SYNTAX");
  const name = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pos = token.indexOf("=");
    if (pos < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, pos).toLowerCase();
    const value = token.slice(pos + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
    args[key] = value;
  }
  return { name, args };
}

function decodeInt(args, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("ARG");
  const raw = args[key];
  if (!/^[+-]?\d+$/.test(raw)) throw new LexError("ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new LexError("ARG");
  return value;
}

function decodeOptionalInt(args, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) return fallback;
  return decodeInt(args, key, low, high);
}

function validateKeys(args, required, optional) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("ARG");
  }
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
}

function decodeChoice(args, key, choices, fallback) {
  const value = Object.prototype.hasOwnProperty.call(args, key) ? args[key].toLowerCase() : fallback;
  if (!choices.has(value)) throw new LexError("ARG");
  return value;
}

module.exports = { LexError, parseLine, decodeInt, decodeOptionalInt, validateKeys, decodeChoice };
