'use strict';

const MAX_TOKEN_LEN = 24;

function makeError(code) {
  const err = new Error(code);
  err.code = code;
  return err;
}

function splitLine(line) {
  const body = line.trim();
  if (body === '') {
    return [];
  }
  return body.split(/\s+/);
}

function isIntegerToken(text) {
  if (!text) {
    return false;
  }
  let digits = text;
  if (text[0] === '-') {
    digits = text.slice(1);
  }
  if (!digits) {
    return false;
  }
  if (digits.length > 1 && digits[0] === '0') {
    return false;
  }
  for (let i = 0; i < digits.length; i += 1) {
    const ch = digits[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  return true;
}

function decodeInt(text, low, high) {
  if (!isIntegerToken(text)) {
    throw makeError('TYPE');
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    throw makeError('RANGE');
  }
  return value;
}

function decodeEnum(text, allowed) {
  if (allowed.indexOf(text) === -1) {
    throw makeError('ARG');
  }
  return text;
}

function parsePairs(tokens, allowed) {
  if (tokens.length > allowed.length) {
    throw makeError('SYNTAX');
  }
  const result = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    if (token.length > MAX_TOKEN_LEN || token.indexOf('=') === -1) {
      throw makeError('SYNTAX');
    }
    const split = token.indexOf('=');
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!key || !value || allowed.indexOf(key) === -1) {
      throw makeError('SYNTAX');
    }
    if (Object.prototype.hasOwnProperty.call(result, key)) {
      throw makeError('SYNTAX');
    }
    result[key] = value;
  }
  return result;
}

module.exports = { makeError, splitLine, isIntegerToken, decodeInt, decodeEnum, parsePairs };
