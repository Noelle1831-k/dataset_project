"use strict";

const KEY_PATTERN = /^[A-Za-z0-9_]+$/;
const DIGITS = /^[0-9]+$/;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

function splitLine(line) {
  const stripped = line.trim();
  if (!stripped) {
    return { command: "", fields: [], error: null };
  }
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  const fields = [];
  const seen = new Set();
  for (let index = 1; index < parts.length; index += 1) {
    const raw = parts[index];
    const equalAt = raw.indexOf("=");
    if (equalAt < 0) {
      return { command, fields: [], error: "ERR SYNTAX" };
    }
    const key = raw.slice(0, equalAt);
    const value = raw.slice(equalAt + 1);
    if (!key || !value || !KEY_PATTERN.test(key)) {
      return { command, fields: [], error: "ERR SYNTAX" };
    }
    const lower = key.toLowerCase();
    if (seen.has(lower)) {
      return { command, fields: [], error: "ERR SYNTAX" };
    }
    seen.add(lower);
    fields.push({ key: lower, value });
  }
  return { command, fields, error: null };
}

function fieldMap(fields) {
  const table = {};
  for (const field of fields) {
    table[field.key] = field.value;
  }
  return table;
}

function decodeInt(value, low, high) {
  if (!DIGITS.test(value)) {
    return { value: null, error: "ERR BAD_ARG" };
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return { value: null, error: "ERR BAD_ARG" };
  }
  return { value: number, error: null };
}

function decodeEnum(value, allowed) {
  const token = value.toUpperCase();
  if (!allowed.includes(token)) {
    return { value: null, error: "ERR BAD_ARG" };
  }
  return { value: token, error: null };
}

function checkId(value, low = 1, high = 24) {
  if (value.length < low || value.length > high || !ID_PATTERN.test(value)) {
    return { value: null, error: "ERR BAD_ARG" };
  }
  return { value, error: null };
}

module.exports = { splitLine, fieldMap, decodeInt, decodeEnum, checkId };
