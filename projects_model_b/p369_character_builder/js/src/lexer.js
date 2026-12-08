"use strict";

const INT_RE = /^-?\d+$/;
const ID_RE = /^[A-Za-z0-9_-]+$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text || text.startsWith("#")) return null;
  if (text.length > 4096) throw new LexError("SYNTAX");
  const parts = text.split(/\s+/);
  if (parts.length > 24) throw new LexError("SYNTAX");
  const command = parts[0].toUpperCase();
  if (!/^[A-Z][A-Z0-9_]*$/.test(command)) throw new LexError("SYNTAX");
  const args = {};
  for (const part of parts.slice(1)) {
    const pieces = part.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1]) throw new LexError("SYNTAX");
    const key = pieces[0].toLowerCase();
    if (!KEY_RE.test(key)) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
    args[key] = pieces[1];
  }
  return { command, args };
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new LexError("BAD_ARG");
  }
  for (const key of required) {
    if (!(key in args)) throw new LexError("BAD_ARG");
  }
  return args;
}

function decodeInt(value, low, high) {
  if (typeof value !== "string" || !INT_RE.test(value)) throw new LexError("BAD_ARG");
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new LexError("BAD_ARG");
  }
  return number;
}

function decodeEnum(value, choices) {
  if (typeof value !== "string") throw new LexError("BAD_ARG");
  const token = value.toUpperCase();
  if (!choices.includes(token)) throw new LexError("BAD_ARG");
  return token;
}

function decodeIdentifier(value, maxLen = 24) {
  if (typeof value !== "string" || value.length < 1 || value.length > maxLen) {
    throw new LexError("BAD_ARG");
  }
  if (!ID_RE.test(value)) throw new LexError("BAD_ARG");
  return value;
}

module.exports = {
  LexError, tokenize, requireKeys, decodeInt, decodeEnum, decodeIdentifier,
};
