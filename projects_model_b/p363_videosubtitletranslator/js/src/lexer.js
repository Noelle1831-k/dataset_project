'use strict';

const KEY_MAX = 12;
const VAL_MAX = 32;
const SLUG_MAX = 24;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isName(text) {
  if (!text || text.length > KEY_MAX) return false;
  for (const ch of text) {
    const ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
      || (ch >= '0' && ch <= '9') || ch === '_';
    if (!ok) return false;
  }
  return true;
}

function splitTokens(line) {
  const trimmed = line.trim();
  if (!trimmed) return [];
  return trimmed.split(/\s+/);
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) throw new LexError('SYNTAX');
  const verb = tokens[0].toUpperCase();
  if (!isName(verb)) throw new LexError('SYNTAX');
  const fields = {};
  for (const tok of tokens.slice(1)) {
    const eq = tok.indexOf('=');
    if (eq <= 0 || eq !== tok.lastIndexOf('=')) throw new LexError('SYNTAX');
    const key = tok.slice(0, eq);
    const raw = tok.slice(eq + 1);
    if (!isName(key) || raw.length === 0 || raw.length > VAL_MAX) {
      throw new LexError('SYNTAX');
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError('SYNTAX');
    }
    fields[key] = raw;
  }
  return { verb, fields };
}

function parseIntField(raw, low, high) {
  if (raw === undefined || !/^[0-9]+$/.test(raw) || raw.length > 12) {
    throw new LexError('ARG');
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) throw new LexError('RANGE');
  return value;
}

function parseWord(raw, lowLen = 1, highLen = SLUG_MAX) {
  if (raw === undefined || raw.length < lowLen || raw.length > highLen) {
    throw new LexError('ARG');
  }
  for (const ch of raw) {
    const ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch === '_';
    if (!ok) throw new LexError('ARG');
  }
  return raw;
}

function parseEnum(raw, allowed) {
  if (raw === undefined || !allowed.includes(raw)) throw new LexError('ARG');
  return raw;
}

function hasOnly(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new LexError('SYNTAX');
  }
}

function requireFields(fields, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) {
      throw new LexError('ARG');
    }
  }
}

module.exports = {
  LexError,
  splitTokens,
  parseLine,
  parseIntField,
  parseWord,
  parseEnum,
  hasOnly,
  requireFields,
};
