"use strict";

// Token grammar is intentionally strict: command words plus unique key=value pairs.
const MAX_ARGS = 12;
const MAX_TOKEN = 64;
const NUMBER_PATTERN = /^[+-]?[0-9]+$/;

function isIdentifier(text) {
  return text.length <= 20 && /^[A-Za-z0-9_]+$/.test(text);
}

function readInteger(parsed, key, defaultValue, low, high) {
  if (!Object.prototype.hasOwnProperty.call(parsed.args, key)) {
    if (defaultValue !== undefined) {
      return { value: defaultValue, error: null };
    }
    return { value: null, error: "SYNTAX" };
  }
  const text = parsed.args[key];
  if (!NUMBER_PATTERN.test(text)) {
    return { value: null, error: "ARG" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return { value: null, error: "ARG" };
  }
  if ((low !== undefined && value < low) ||
      (high !== undefined && value > high)) {
    return { value: null, error: "ARG" };
  }
  return { value: value, error: null };
}

function hasOnly(parsed, allowed) {
  for (const key of Object.keys(parsed.args)) {
    if (!allowed.includes(key)) return false;
  }
  return true;
}

function parseLine(text) {
  const stripped = text.trim();
  if (stripped.length === 0) return { parsed: null, error: null };
  const fields = stripped.split(/\s+/);
  if (fields.length > MAX_ARGS + 1) {
    return { parsed: null, error: "SYNTAX" };
  }
  const command = fields[0];
  if (!/^[A-Za-z]+$/.test(command) || command.length > 24) {
    return { parsed: null, error: "SYNTAX" };
  }
  const args = {};
  for (let index = 1; index < fields.length; index += 1) {
    const field = fields[index];
    if (field.length > MAX_TOKEN) {
      return { parsed: null, error: "SYNTAX" };
    }
    const equals = field.indexOf("=");
    if (equals < 1 || equals !== field.lastIndexOf("=") ||
        equals === field.length - 1) {
      return { parsed: null, error: "SYNTAX" };
    }
    const key = field.slice(0, equals);
    const value = field.slice(equals + 1);
    if (!/^[a-z]+$/.test(key) ||
        Object.prototype.hasOwnProperty.call(args, key)) {
      return { parsed: null, error: "SYNTAX" };
    }
    args[key] = value;
  }
  const parsed = {
    command: command,
    args: args,
    has: function (key) {
      return Object.prototype.hasOwnProperty.call(args, key);
    },
    value: function (key, fallback) {
      return Object.prototype.hasOwnProperty.call(args, key) ? args[key] : fallback;
    },
    integer: function (key, defaultValue, low, high) {
      return readInteger(parsed, key, defaultValue, low, high);
    }
  };
  return { parsed: parsed, error: null };
}

module.exports = { parseLine, hasOnly, isIdentifier, readInteger };
