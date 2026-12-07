"use strict";

const INT_RE = /^-?[0-9]+$/;
const TOKEN_RE = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) throw new LexError("SYNTAX");
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const equalAt = item.indexOf("=");
    if (equalAt < 1 || equalAt === item.length - 1) throw new LexError("SYNTAX");
    const key = item.slice(0, equalAt).toLowerCase();
    const value = item.slice(equalAt + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("SYNTAX");
    pairs[key] = value;
  }
  return { command, pairs };
}

function parseInteger(raw, low, high) {
  if (raw.length > 12 || !INT_RE.test(raw)) throw new LexError("ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new LexError("ARG");
  return value;
}

function parseIdentifier(raw, maximum) {
  if (raw.length > maximum || !TOKEN_RE.test(raw)) throw new LexError("ARG");
  return raw;
}

function parseChoice(raw, choices, fallback) {
  if (raw === undefined) return fallback;
  if (!choices.includes(raw)) throw new LexError("ARG");
  return raw;
}

function ensureKeys(pairs, required = [], optional = []) {
  for (const key of Object.keys(pairs)) {
    if (!required.includes(key) && !optional.includes(key)) throw new LexError("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new LexError("ARG");
  }
}

module.exports = { LexError, tokenize, parseInteger, parseIdentifier, parseChoice, ensureKeys };
