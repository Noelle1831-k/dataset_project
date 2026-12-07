"use strict";
// Strict whitespace tokenizer and scalar decoders for the line protocol.
const MAX_LINE = 512;
const MAX_FIELDS = 12;
const INT_RE = /^-?[0-9]+$/;
const TEXT_RE = /^[A-Za-z0-9_.:-]+$/;

function tokenize(line) {
  const text = line.trim();
  if (!text || text.length > MAX_LINE) return null;
  return text.split(/\s+/);
}

function decodeInt(raw) {
  if (raw === undefined || !INT_RE.test(raw)) return null;
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value)) return null;
  return value;
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens === null) return { ok: false, code: "SYNTAX" };
  if (tokens.length - 1 > MAX_FIELDS) return { ok: false, code: "ARG" };
  const fields = {};
  for (const token of tokens.slice(1)) {
    if (token.split("=").length !== 2) return { ok: false, code: "SYNTAX" };
    const pieces = token.split("=");
    const key = pieces[0];
    const value = pieces[1];
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, code: "ARG" };
    }
    fields[key] = value;
  }
  return { ok: true, command: tokens[0], fields };
}

function checkKeys(fields, allowed) {
  return Object.keys(fields).every((key) => allowed.includes(key));
}

function intField(fields, name, minimum, maximum, required = true, fallback = 0) {
  if (!Object.prototype.hasOwnProperty.call(fields, name)) {
    if (required) return { ok: false, code: "ARG" };
    return { ok: true, value: fallback };
  }
  const value = decodeInt(fields[name]);
  if (value === null) return { ok: false, code: "ARG" };
  if (value < minimum || value > maximum) return { ok: false, code: "RANGE" };
  return { ok: true, value };
}

function textField(fields, name, required = true, fallback = "") {
  if (!Object.prototype.hasOwnProperty.call(fields, name)) {
    if (required) return { ok: false, code: "ARG" };
    return { ok: true, value: fallback };
  }
  const value = fields[name];
  if (value.length > 32 || !TEXT_RE.test(value)) {
    return { ok: false, code: "ARG" };
  }
  return { ok: true, value };
}

module.exports = { parseLine, decodeInt, checkKeys, intField, textField };
