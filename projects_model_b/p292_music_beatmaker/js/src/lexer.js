"use strict";

class InputError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
    this.detail = detail || code;
  }
}

const VERBS = [
  "DEFINE", "PLACE", "REMOVE", "CONFIG", "FILTER", "ROLLBACK", "REPORT",
  "EXIT", "QUIT",
];

function tokenize(raw) {
  const trimmed = raw.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0].length === 0 || parts[1].length === 0) {
      throw new InputError("SYNTAX", "expected key=value");
    }
    if (Object.prototype.hasOwnProperty.call(fields, parts[0])) {
      throw new InputError("DUP_KEY", "duplicate field");
    }
    fields[parts[0]] = parts[1];
  }
  return fields;
}

function asInt(fields, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) throw new InputError("MISSING", "missing " + key);
    return undefined;
  }
  const text = fields[key];
  if (!/^\d+$/.test(text)) throw new InputError("BAD_INT", "invalid integer " + key);
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("RANGE", "out of range " + key);
  }
  return value;
}

function asWord(fields, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) throw new InputError("MISSING", "missing " + key);
    return undefined;
  }
  const text = fields[key];
  if (text.length > 48 || !/^[A-Za-z0-9]+$/.test(text)) {
    throw new InputError("BAD_ID", "invalid identifier");
  }
  return text;
}

function asChoice(fields, key, choices, fallback = undefined) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback !== undefined) return fallback;
    throw new InputError("MISSING", "missing " + key);
  }
  const value = fields[key];
  if (!choices.includes(value)) throw new InputError("BAD_CHOICE", "invalid " + key);
  return value;
}

function parseLine(raw) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) return null;
  const verb = tokens[0].toUpperCase();
  if (!VERBS.includes(verb)) throw new InputError("BAD_VERB", "unknown command");
  return { verb, fields: decodeFields(tokens.slice(1)) };
}

module.exports = { InputError, tokenize, decodeFields, asInt, asWord, asChoice, parseLine };
