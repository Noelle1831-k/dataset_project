"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const TITLE_RE = /^[A-Za-z0-9_.-]{1,24}$/;
const INTEGER_RE = /^[+-]?[0-9]+$/;
const INT32_LIMIT = 2147483647;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || !INTEGER_RE.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isInteger(value) || value < -INT32_LIMIT - 1 || value > INT32_LIMIT) {
    return null;
  }
  return value;
}

function validId(text) {
  return typeof text === "string" && ID_RE.test(text);
}

function canonicalId(text) {
  return validId(text) ? text.toUpperCase() : null;
}

function validTitle(text) {
  return typeof text === "string" && TITLE_RE.test(text);
}

function splitPair(text) {
  const at = text.indexOf("=");
  if (at <= 0 || at === text.length - 1) {
    return null;
  }
  return { key: text.slice(0, at).toLowerCase(), value: text.slice(at + 1) };
}

module.exports = {
  tokenize,
  parseInteger,
  validId,
  canonicalId,
  validTitle,
  splitPair,
};
