'use strict';

// Tokenizer and typed decoders for the sales line protocol.

const MAX_ID_LEN = 16;
const MAX_AMOUNT = 9999999;
const MAX_UNITS = 9999;
const KEY_PATTERN = /^[a-z0-9_]+=$/;
const INT_PATTERN = /^[0-9]+$/;

class LexError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
    this.detail = detail || '';
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token !== '');
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    throw new LexError('ERR SYNTAX', 'empty');
  }
  const verb = tokens[0].toUpperCase();
  if (!/^[A-Z]+$/.test(verb)) {
    throw new LexError('ERR SYNTAX', 'verb');
  }
  return { verb, args: tokens.slice(1) };
}

function parseFields(argTokens) {
  const fields = {};
  let index = 0;
  while (index < argTokens.length) {
    const token = argTokens[index];
    index += 1;
    const split = token.indexOf('=');
    if (split < 0) {
      throw new LexError('ERR SYNTAX', 'token');
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!KEY_PATTERN.test(key + '=')) {
      throw new LexError('ERR SYNTAX', 'key');
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError('ERR BAD_ARG', 'duplicate:' + key);
    }
    if (value === '') {
      throw new LexError('ERR BAD_ARG', 'empty:' + key);
    }
    fields[key] = value;
  }
  return fields;
}

function requireKeys(fields, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError('ERR BAD_ARG', 'missing:' + key);
    }
  }
  for (const key of Object.keys(fields)) {
    if (!required.includes(key)) {
      throw new LexError('ERR BAD_ARG', 'unknown:' + key);
    }
  }
  return fields;
}

function decodeInt(raw, low, high, name) {
  const text = String(raw).trim();
  if (text.length === 0 || !INT_PATTERN.test(text)) {
    throw new LexError('ERR BAD_ARG', 'int:' + name);
  }
  if (text.length > 1 && text.charAt(0) === '0') {
    throw new LexError('ERR BAD_ARG', 'pad:' + name);
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError('ERR BAD_ARG', 'range:' + name);
  }
  return value;
}

function decodeName(raw, name) {
  const text = String(raw);
  if (text.length === 0 || text.length > MAX_ID_LEN) {
    throw new LexError('ERR BAD_ARG', 'len:' + name);
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text.charAt(index);
    const alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
    if (!alnum && ch !== '_' && ch !== '-') {
      throw new LexError('ERR BAD_ARG', 'char:' + name);
    }
  }
  return text;
}

function decodeChoice(raw, allowed, name) {
  const upper = String(raw).toUpperCase();
  if (!allowed.includes(upper)) {
    throw new LexError('ERR BAD_ARG', 'enum:' + name);
  }
  return upper;
}

module.exports = {
  MAX_ID_LEN,
  MAX_AMOUNT,
  MAX_UNITS,
  LexError,
  tokenize,
  splitCommand,
  parseFields,
  requireKeys,
  decodeInt,
  decodeName,
  decodeChoice,
};
