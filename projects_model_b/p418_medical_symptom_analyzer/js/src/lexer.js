"use strict";

const ID_RE = /^[A-Za-z0-9_]{1,24}$/;
const NAME_RE = /^[A-Za-z][A-Za-z0-9_-]{1,23}$/;
const SYM_RE = /^[a-z][a-z0-9_]{1,11}$/;
const INT_RE = /^[+-]?[0-9]+$/;

const MAX_SYMS = 8;
const FIELD_KEYS = ["acuity", "weight", "symptoms"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") return [];
  return trimmed.split(/\s+/);
}

function decodeBound(text, low, high) {
  if (text === undefined || text === null || text === "") return null;
  if (!INT_RE.test(text)) return null;
  const value = Number(text);
  if (!Number.isInteger(value)) return null;
  if (value < low || value > high) return null;
  return value;
}

function decodeSymptoms(text) {
  if (text === undefined || text === null || text === "") return null;
  const parts = text.split(",");
  if (parts.length > MAX_SYMS) return null;
  const found = new Set();
  for (let i = 0; i < parts.length; i += 1) {
    if (!SYM_RE.test(parts[i])) return null;
    found.add(parts[i]);
  }
  return Array.from(found).sort();
}

function decodeFields(tokens) {
  const fields = new Map();
  if (tokens.length === 0) return { fields: null, error: "SYNTAX" };
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    const at = token.indexOf("=");
    if (at < 0) return { fields: null, error: "BAD_FIELD" };
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (!FIELD_KEYS.includes(key) || fields.has(key)) {
      return { fields: null, error: "BAD_FIELD" };
    }
    fields.set(key, raw);
  }
  return { fields, error: null };
}

module.exports = {
  ID_RE, NAME_RE, SYM_RE, MAX_SYMS, FIELD_KEYS,
  tokenize, decodeBound, decodeSymptoms, decodeFields,
};
