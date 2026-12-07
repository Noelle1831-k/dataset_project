"use strict";

const MAX_LINE = 8192;
const MAX_FIELDS = 12;

function failure(code) {
  return { ok: false, error: code };
}

function validKey(key) {
  return Boolean(key) && key.length <= 20 && /^[a-z0-9_]+$/.test(key);
}

function parseLine(line) {
  if (line.length > MAX_LINE) return failure("SYNTAX");
  const trimmed = line.trim();
  if (!trimmed) return { ok: true, command: null, fields: {} };
  const parts = trimmed.split(/\s+/);
  if (parts.length - 1 > MAX_FIELDS) return failure("SYNTAX");
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) return failure("SYNTAX");
  const fields = {};
  for (const token of parts.slice(1)) {
    const at = token.indexOf("=");
    if (at <= 0 || at !== token.lastIndexOf("=")) return failure("SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!validKey(key) || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      return failure("SYNTAX");
    }
    fields[key] = value;
  }
  return { ok: true, command, fields };
}

function ensureKeys(fields, allowed, required) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) return "ARG";
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) return "ARG";
  }
  return null;
}

function readInt(fields, key, minimum, maximum, required = true, fallback = null) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return required ? failure("ARG") : { ok: true, value: fallback };
  }
  const text = fields[key];
  if (!/^-[0-9]+$/.test(text) && !/^[0-9]+$/.test(text)) return failure("ARG");
  const digits = text.startsWith("-") ? text.slice(1) : text;
  if (!digits || digits.length > 9) return failure("ARG");
  const value = Number(text);
  if (value < minimum || value > maximum) return failure("RANGE");
  return { ok: true, value };
}

function readWord(fields, key, maximum = 24, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return required ? failure("ARG") : { ok: true, value: null };
  }
  const value = fields[key];
  if (!value || value.length > maximum || !/^[A-Za-z0-9_-]+$/.test(value)) {
    return failure("ARG");
  }
  return { ok: true, value };
}

module.exports = { parseLine, ensureKeys, readInt, readWord, failure };
