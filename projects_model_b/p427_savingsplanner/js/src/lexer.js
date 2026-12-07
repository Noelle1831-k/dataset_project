'use strict';

const VERBS = ['INCOME', 'EXPENSE', 'GOAL', 'FUND', 'REPORT', 'LEADERBOARD',
  'ROLLBACK', 'EXIT', 'QUIT'];
const MAX_FIELDS = 8;
const MAX_VALUE_LEN = 24;
const MAX_KEY_LEN = 15;
const VERB_RE = /^[A-Z][A-Z0-9]{0,23}$/;
const KEY_RE = /^[a-z][a-z_]{0,14}$/;
const INT_RE = /^-?[0-9]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.isProtocol = true;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((piece) => piece.length > 0);
  if (parts.length === 0) {
    throw new ProtocolError('EMPTY');
  }
  const verb = parts[0];
  if (!VERB_RE.test(verb)) {
    throw new ProtocolError('SYNTAX');
  }
  if (!VERBS.includes(verb)) {
    throw new ProtocolError('UNKNOWN');
  }
  if (parts.length - 1 > MAX_FIELDS) {
    throw new ProtocolError('SYNTAX');
  }
  const fields = new Map();
  for (const token of parts.slice(1)) {
    const cut = token.indexOf('=');
    if (cut < 0) {
      throw new ProtocolError('SYNTAX');
    }
    const key = token.slice(0, cut);
    const value = token.slice(cut + 1);
    if (!KEY_RE.test(key) || key.length > MAX_KEY_LEN || fields.has(key)) {
      throw new ProtocolError('SYNTAX');
    }
    if (value.length === 0) {
      throw new ProtocolError('SYNTAX');
    }
    if (value.length > MAX_VALUE_LEN) {
      throw new ProtocolError('RANGE');
    }
    fields.set(key, value);
  }
  return { verb, fields };
}

function parseIntStrict(text) {
  if (!INT_RE.test(text)) {
    throw new ProtocolError('TYPE');
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function needInt(fields, key) {
  if (!fields.has(key)) {
    throw new ProtocolError('SYNTAX');
  }
  return parseIntStrict(fields.get(key));
}

function optInt(fields, key) {
  if (!fields.has(key)) {
    return undefined;
  }
  return parseIntStrict(fields.get(key));
}

function needStr(fields, key, maxLen = MAX_VALUE_LEN) {
  if (!fields.has(key)) {
    throw new ProtocolError('SYNTAX');
  }
  const value = fields.get(key);
  if (value.length > maxLen) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function optStr(fields, key, maxLen = MAX_VALUE_LEN) {
  if (!fields.has(key)) {
    return undefined;
  }
  const value = fields.get(key);
  if (value.length > maxLen) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function rejectExtra(fields, allowed) {
  for (const key of fields.keys()) {
    if (!allowed.includes(key)) {
      throw new ProtocolError('SYNTAX');
    }
  }
}

module.exports = { ProtocolError, tokenize, parseIntStrict, needInt, optInt,
  needStr, optStr, rejectExtra, MAX_VALUE_LEN };
