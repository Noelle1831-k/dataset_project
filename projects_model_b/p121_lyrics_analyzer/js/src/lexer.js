'use strict';

const MISSING_ARG = 'MISSING_ARG';
const BAD_ARG = 'BAD_ARG';
const INT_LIMIT = 100000000;

function splitCommand(line) {
  const body = line.trim();
  if (body === '') {
    return { command: null, rest: '' };
  }
  let cut = -1;
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    if (ch === ' ' || ch === '\t') {
      cut = index;
      break;
    }
  }
  if (cut < 0) {
    return { command: body.toUpperCase(), rest: '' };
  }
  return { command: body.slice(0, cut).toUpperCase(), rest: body.slice(cut).trim() };
}

function takePair(rest) {
  const body = rest.trim();
  if (body === '') {
    throw new Error(MISSING_ARG);
  }
  let cut = body.length;
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    if (ch === ' ' || ch === '\t') {
      cut = index;
      break;
    }
  }
  const token = body.slice(0, cut);
  const remainder = body.slice(cut).trim();
  const eq = token.indexOf('=');
  if (eq < 0) {
    throw new Error(BAD_ARG);
  }
  const key = token.slice(0, eq);
  const value = token.slice(eq + 1);
  if (key === '' || value === '') {
    throw new Error(MISSING_ARG);
  }
  return { key: key.toLowerCase(), value, remainder };
}

function splitPairs(rest) {
  if (rest.trim() === '') {
    throw new Error(MISSING_ARG);
  }
  const pairs = {};
  const tokens = rest.trim().split(/\s+/);
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const eq = token.indexOf('=');
    if (eq < 0) {
      throw new Error(BAD_ARG);
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (key === '' || value === '') {
      throw new Error(MISSING_ARG);
    }
    pairs[key.toLowerCase()] = value;
  }
  return pairs;
}

function parseInteger(text) {
  if (text === '') {
    throw new Error(BAD_ARG);
  }
  let start = 0;
  let sign = 1;
  if (text[0] === '-') {
    sign = -1;
    start = 1;
  } else if (text[0] === '+') {
    start = 1;
  }
  if (start >= text.length) {
    throw new Error(BAD_ARG);
  }
  let value = 0;
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new Error(BAD_ARG);
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      throw new Error(BAD_ARG);
    }
  }
  return sign * value;
}

function tokenizeWords(text) {
  const tokens = [];
  let letters = 0;
  let buffer = '';
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const code = ch.charCodeAt(0);
    const isUpper = code >= 65 && code <= 90;
    const isLower = code >= 97 && code <= 122;
    if (isUpper || isLower) {
      buffer += ch.toLowerCase();
    } else if (buffer !== '') {
      tokens.push(buffer);
      letters += buffer.length;
      buffer = '';
    }
  }
  if (buffer !== '') {
    tokens.push(buffer);
    letters += buffer.length;
  }
  return { tokens, letters };
}

module.exports = {
  MISSING_ARG, BAD_ARG, INT_LIMIT, splitCommand, takePair, splitPairs,
  parseInteger, tokenizeWords,
};
