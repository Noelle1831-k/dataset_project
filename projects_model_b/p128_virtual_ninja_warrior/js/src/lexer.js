'use strict';

/**
 * Stable protocol error carrying the exact ERR code expected by the router.
 */
class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = 'LexError';
    this.code = code;
  }
}

const INTEGER_PATTERN = /^-?[0-9]+$/;
const IDENTIFIER_PATTERN = /[\p{L}\p{N}_-]/u;

function tokenizeLine(rawLine) {
  const text = rawLine === null || rawLine === undefined ? '' : String(rawLine);
  const trimmed = text.trim();
  if (trimmed === '') {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (typeof token !== 'string' || !INTEGER_PATTERN.test(token)) {
    throw new LexError('NUMBER');
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError('RANGE');
  }
  return value;
}

function parseIdentifier(token, maximum, errorCode) {
  const symbols = Array.from(token === null || token === undefined ? '' : token);
  if (symbols.length === 0 || symbols.length > maximum) {
    throw new LexError(errorCode);
  }
  for (const symbol of symbols) {
    if (!IDENTIFIER_PATTERN.test(symbol)) {
      throw new LexError(errorCode);
    }
  }
  return token;
}

function parseId(token) {
  return parseIdentifier(token, 16, 'ID');
}

function parseName(token) {
  return parseIdentifier(token, 24, 'NAME');
}

function parseStatus(token) {
  const value = String(token).toUpperCase();
  if (value !== 'ANY' && value !== 'ACTIVE' && value !== 'DOWN') {
    throw new LexError('STATUS');
  }
  return value;
}

module.exports = {
  LexError,
  tokenizeLine,
  parseInteger,
  parseIdentifier,
  parseId,
  parseName,
  parseStatus,
};
