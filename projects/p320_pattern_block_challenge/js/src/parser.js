'use strict';

const VALID_SHAPES = ['SQ', 'LN', 'L', 'T', 'Z'];
const ID_CHARS = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-';
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let body = token;
  if (token[0] === '+' || token[0] === '-') {
    body = token.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const digit = body.charCodeAt(i);
    if (digit < 48 || digit > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > INT_LIMIT) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token.length < 1 || token.length > 32) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (ID_CHARS.indexOf(token[i]) < 0) {
      return false;
    }
  }
  return true;
}

function validShape(token) {
  return VALID_SHAPES.indexOf(token) >= 0;
}

function intInRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function commandError(code) {
  return 'ERR ' + code;
}

module.exports = {
  VALID_SHAPES,
  tokenize,
  parseInteger,
  validId,
  validShape,
  intInRange,
  commandError,
};
