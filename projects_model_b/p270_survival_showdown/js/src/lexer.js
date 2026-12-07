"use strict";
const INT_PATTERN = /^-?[0-9]+$/;
const IDENT_PATTERN = /^[A-Za-z0-9_]{1,12}$/;
const MAX_TOKENS = 12;

function stripLine(line) {
  const cut = line.indexOf("#");
  const body = cut >= 0 ? line.slice(0, cut) : line;
  return body.trim();
}

function tokenize(line) {
  const clean = stripLine(line);
  if (clean === "") {
    return { command: null, tokens: null, error: null };
  }
  const parts = clean.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    return { command: null, tokens: null, error: "SYNTAX" };
  }
  const command = parts[0].toUpperCase();
  const tokens = {};
  for (let index = 1; index < parts.length; index += 1) {
    const piece = parts[index];
    const split = piece.indexOf("=");
    if (split <= 0 || split === piece.length - 1) {
      return { command, tokens: null, error: "SYNTAX" };
    }
    const key = piece.slice(0, split).toLowerCase();
    const value = piece.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(tokens, key)) {
      return { command, tokens: null, error: "BAD_ARG" };
    }
    tokens[key] = value;
  }
  return { command, tokens, error: null };
}

function decodeInteger(text, low, high) {
  if (!INT_PATTERN.test(text)) {
    return { value: null, error: "BAD_ARG" };
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value < low || value > high) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value, error: null };
}

function decodeIdent(text) {
  if (!IDENT_PATTERN.test(text)) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value: text, error: null };
}

function decodeChoice(text, allowed) {
  if (!allowed.includes(text)) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value: text, error: null };
}

function checkKeys(tokens, required, optional) {
  const allowed = new Set(required.concat(optional || []));
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(tokens, key)) {
      return "BAD_ARG";
    }
  }
  for (const key of Object.keys(tokens)) {
    if (!allowed.has(key)) {
      return "BAD_ARG";
    }
  }
  return null;
}

module.exports = { tokenize, decodeInteger, decodeIdent, decodeChoice, checkKeys };
