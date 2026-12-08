/** Protocol tokenization and typed scalar decoders. */
"use strict";

const KEY_PATTERN = /^[a-z][a-z0-9_]{0,11}$/;
const VALUE_PATTERN = /^-?[A-Za-z0-9_]{1,31}$/;
const COMMAND_PATTERN = /^[A-Z]+$/;
const MAX_PAIRS = 7;

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) {
    return { command: "", fields: {}, error: "BLANK" };
  }
  const command = parts[0];
  if (!COMMAND_PATTERN.test(command)) {
    return { command: "", fields: {}, error: "SYNTAX" };
  }
  const fields = {};
  let pairs = 0;
  for (const token of parts.slice(1)) {
    const splitAt = token.indexOf("=");
    if (splitAt < 0) {
      return { command: "", fields: {}, error: "SYNTAX" };
    }
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (!KEY_PATTERN.test(key) || !VALUE_PATTERN.test(value)) {
      return { command: "", fields: {}, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, key) || pairs >= MAX_PAIRS) {
      return { command: "", fields: {}, error: "SYNTAX" };
    }
    fields[key] = value;
    pairs += 1;
  }
  return { command, fields, error: null };
}

function requireFields(fields, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      return "ARG";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "ARG";
    }
  }
  return null;
}

function decodeInt(fields, key, low, high) {
  const raw = fields[key];
  if (raw === undefined || raw.length > 9 || !/^\d+$/.test(raw)) {
    return { value: null, error: "ARG" };
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    return { value: null, error: "ARG" };
  }
  return { value, error: null };
}

function decodeEnum(fields, key, choices) {
  const raw = fields[key];
  if (raw === undefined || !choices.includes(raw)) {
    return { value: null, error: "ARG" };
  }
  return { value: raw, error: null };
}

module.exports = { parseLine, requireFields, decodeInt, decodeEnum };
