'use strict';

const MAX_ID = 16;
const MAX_LANG = 8;
const MAX_TEXT = 80;
const ID_RE = /^[A-Za-z0-9_-]+$/;
const LANG_RE = /^[a-z]+$/;
const TEXT_RE = /^[\x20-\x7e]+$/;
const DIGITS_RE = /^[0-9]+$/;

function tokenize(line) {
  const body = line.trim();
  if (!body) {
    return [];
  }
  return body.split(/\s+/);
}

function validId(value) {
  return typeof value === 'string' && value.length >= 1 &&
    value.length <= MAX_ID && ID_RE.test(value);
}

function validLang(value) {
  return typeof value === 'string' && value.length >= 2 &&
    value.length <= MAX_LANG && LANG_RE.test(value);
}

function validText(value) {
  return typeof value === 'string' && value.length >= 1 &&
    value.length <= MAX_TEXT && TEXT_RE.test(value);
}

function parseText(tokens, start) {
  if (tokens.length <= start) {
    return null;
  }
  const value = tokens.slice(start).join(' ');
  return validText(value) ? value : null;
}

function parseUint(token, low, high) {
  if (typeof token !== 'string' || !DIGITS_RE.test(token)) {
    return ['ARG', null];
  }
  const value = Number(token);
  if (!Number.isFinite(value) || value < low || value > high) {
    return ['RANGE', null];
  }
  return [null, value];
}

function fail(code, detail) {
  if (detail === undefined) {
    return 'ERR ' + code;
  }
  return 'ERR ' + code + ' ' + detail;
}

module.exports = {
  MAX_ID,
  MAX_LANG,
  MAX_TEXT,
  tokenize,
  validId,
  validLang,
  validText,
  parseText,
  parseUint,
  fail
};
