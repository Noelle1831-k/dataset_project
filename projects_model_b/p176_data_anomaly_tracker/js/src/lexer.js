'use strict';

const INT_MIN = -1000000000;
const INT_MAX = 1000000000;
const NAME_BODY = /^[A-Za-z0-9_-]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token, low = INT_MIN, high = INT_MAX) {
  // Strict decimal decoding keeps parity with the C and Python decoders.
  if (typeof token !== 'string' || !/^[+-]?[0-9]+$/.test(token)) {
    throw new ParseError('BAD_ARG');
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError('BAD_ARG');
  }
  return value;
}

function isValidName(token) {
  if (typeof token !== 'string' || token.length < 1 || token.length > 24) return false;
  if (!/[A-Za-z]/.test(token.charAt(0))) return false;
  return NAME_BODY.test(token);
}

function collectParams(tokens) {
  const params = {};
  for (const token of tokens) {
    const pieces = token.split('=');
    if (pieces.length !== 2) throw new ParseError('SYNTAX');
    const key = pieces[0];
    const value = pieces[1];
    if (key.length === 0 || value.length === 0 || Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ParseError('BAD_ARG');
    }
    params[key] = value;
  }
  return params;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) throw new ParseError('SYNTAX');
  return { command: tokens[0].toUpperCase(), tokens: tokens.slice(1) };
}

module.exports = { ParseError, tokenize, parseInteger, isValidName, collectParams, parseCommand };
