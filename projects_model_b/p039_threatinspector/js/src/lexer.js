"use strict";

const MAX_TOKENS = 14;
const MAX_NUMBER = 1000000;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeInt(raw) {
  const body = raw.startsWith("-") ? raw.slice(1) : raw;
  if (body.length === 0 || body.length > 8 || !/^\d+$/.test(body)) {
    throw new LexError("SYNTAX");
  }
  const value = Number(raw);
  if (!Number.isInteger(value) || Math.abs(value) > MAX_NUMBER) {
    throw new LexError("SCORE");
  }
  return value;
}

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) throw new LexError("SYNTAX");
  const command = parts[0].toUpperCase();
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    if (token.split("=").length !== 2) throw new LexError("SYNTAX");
    const [rawKey, value] = token.split("=");
    const key = rawKey.toLowerCase();
    if (key.length === 0 || value.length === 0 || Object.hasOwn(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireKeys(args, allowed, required) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.hasOwn(args, key)) throw new LexError("ARGS");
  }
}

function optionalInt(args, key, fallback) {
  return Object.hasOwn(args, key) ? decodeInt(args[key]) : fallback;
}

function enforceArity(command, args) {
  if (["REPORT", "EXIT", "QUIT"].includes(command)
      && Object.keys(args).length > 0) {
    throw new LexError("SYNTAX");
  }
}

module.exports = { LexError, parseLine, requireKeys, optionalInt, enforceArity };
