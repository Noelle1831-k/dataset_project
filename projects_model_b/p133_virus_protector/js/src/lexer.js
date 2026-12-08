"use strict";

const ID_RE = /^[A-Za-z0-9_]{1,20}$/;
const ZONE_RE = /^[A-Z]{1,12}$/;
const DIGITS_RE = /^\d{1,5}$/;

function lex(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntTok(token, low, high) {
  if (token === undefined || DIGITS_RE.test(token) === false) return null;
  const value = parseInt(token, 10);
  return value < low || value > high ? null : value;
}

function validId(token) {
  return token !== undefined && ID_RE.test(token);
}

function validZone(token) {
  return token !== undefined && ZONE_RE.test(token);
}

module.exports = { lex, parseIntTok, validId, validZone };
