"use strict";

const INTEGER_RE = /^-?(0|[1-9][0-9]*)$/;
const IDENTIFIER_RE = /^[a-z][a-z0-9_]{2,11}$/;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/[ \t]+/);
}

function parseInteger(token, low, high) {
  if (!INTEGER_RE.test(token)) {
    return { ok: false, value: 0, error: "SYNTAX" };
  }
  const value = parseInt(token, 10);
  if (value < low || value > high) {
    return { ok: false, value: 0, error: "RANGE" };
  }
  return { ok: true, value, error: "" };
}

function parseIdentifier(token) {
  return IDENTIFIER_RE.test(token) ? token : null;
}

function resolveChoice(token, choices) {
  return choices.includes(token) ? token : null;
}

module.exports = { tokenize, parseInteger, parseIdentifier, resolveChoice };
