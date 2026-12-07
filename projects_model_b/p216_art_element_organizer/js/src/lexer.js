"use strict";

const VALID_KINDS = ["image", "icon", "shape", "layer"];

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) return [];
  return trimmed.split(/\s+/);
}

function parseFields(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const separator = token.indexOf("=");
    if (separator < 0 || token.indexOf("=", separator + 1) >= 0) {
      return { ok: false, error: "ERR SYNTAX" };
    }
    const key = token.slice(0, separator);
    const value = token.slice(separator + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, error: "ERR ARG" };
    }
    if (allowed && !allowed.includes(key)) {
      return { ok: false, error: "ERR ARG" };
    }
    fields[key] = value;
  }
  return { ok: true, fields };
}

function parseInteger(text, low, high) {
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return { ok: false, error: "ERR TYPE" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { ok: false, error: "ERR RANGE" };
  }
  return { ok: true, value };
}

function validId(text) {
  return /^[A-Za-z0-9_-]{1,12}$/.test(text);
}

function validText(text, limit = 20) {
  if (!text || text.length < 1 || text.length > limit) return false;
  for (const character of text) {
    const code = character.codePointAt(0);
    if (code < 32 || code > 126 || character === "=") return false;
  }
  return true;
}

function validKind(text) {
  return VALID_KINDS.includes(text);
}

function getField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key) ? fields[key] : undefined;
}

module.exports = {
  VALID_KINDS, tokenize, parseFields, parseInteger, validId, validText,
  validKind, getField,
};
