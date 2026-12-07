'use strict';

// Tokenizer and strict argument decoders shared by the command router.
class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) throw new LexError('SYNTAX');
  return [parts[0].toUpperCase(), parts.slice(1)];
}

function decodePairs(tokens) {
  const params = {};
  for (const token of tokens) {
    const at = token.indexOf('=');
    if (at <= 0 || at === token.length - 1) throw new LexError('SYNTAX');
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!/^[a-z0-9_]+$/.test(key) || Object.prototype.hasOwnProperty.call(params, key)) {
      throw new LexError(key ? 'SYNTAX' : 'BAD_KEY');
    }
    params[key] = value;
  }
  return params;
}

function decodeInt(text, low, high) {
  if (typeof text !== 'string' || text.length === 0) throw new LexError('BAD_VALUE');
  let at = 0;
  let sign = 1;
  if (text[0] === '+' || text[0] === '-') {
    sign = text[0] === '-' ? -1 : 1;
    at = 1;
  }
  if (at >= text.length) throw new LexError('BAD_VALUE');
  let total = 0;
  for (; at < text.length; at += 1) {
    const code = text.charCodeAt(at);
    if (code < 48 || code > 57) throw new LexError('BAD_VALUE');
    total = total * 10 + (code - 48);
    if (total > high + 1) throw new LexError('BAD_VALUE');
  }
  total *= sign;
  if (total < low || total > high) throw new LexError('BAD_VALUE');
  return total;
}

function decodeId(text) {
  if (!text || text.length > 12 || !/^[A-Za-z0-9._-]+$/.test(text)) {
    throw new LexError('BAD_VALUE');
  }
  return text;
}

function decodeName(text) {
  if (!text || text.length > 24 || !/^[A-Za-z0-9._-]+$/.test(text)) {
    throw new LexError('BAD_VALUE');
  }
  return text;
}

function requireParam(params, key) {
  if (!(key in params)) throw new LexError('MISSING_ID');
  return params[key];
}

module.exports = { LexError, splitLine, decodePairs, decodeInt, decodeId, decodeName, requireParam };
