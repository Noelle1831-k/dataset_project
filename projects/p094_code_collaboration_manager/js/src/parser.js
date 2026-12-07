"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const PATH_CHARS = ID_CHARS + "/.";
const INT_RE = /^-?[0-9]+$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  return parts.filter((part) => part.length > 0);
}

function isIntToken(tok) {
  return typeof tok === "string" && INT_RE.test(tok);
}

function parseInteger(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  return Number(tok);
}

function inRange(tok, low, high) {
  const value = parseInteger(tok);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validText(tok, limit, allowed) {
  if (!tok || tok.length > limit) {
    return false;
  }
  let idx = 0;
  while (idx < tok.length) {
    if (allowed.indexOf(tok[idx]) < 0) {
      return false;
    }
    idx += 1;
  }
  return true;
}

function validId(tok) {
  return validText(tok, 16, ID_CHARS);
}

function validPath(tok) {
  return validText(tok, 48, PATH_CHARS);
}

function expect(tokens, count) {
  return tokens.length === count;
}

module.exports = { ID_CHARS, PATH_CHARS, tokenize, isIntToken, parseInteger, inRange, validText, validId, validPath, expect };
