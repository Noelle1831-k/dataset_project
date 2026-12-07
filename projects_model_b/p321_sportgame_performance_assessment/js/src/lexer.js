"use strict";

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseArgs(tokens) {
  const args = Object.create(null);
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2) return null;
    const key = parts[0];
    const value = parts[1];
    if (!key || !value) return null;
    if (!/[a-z]/.test(key) || key !== key.toLowerCase()) return null;
    if (key in args) return null;
    args[key] = value;
  }
  return args;
}

function parseInteger(value) {
  if (value === null || value === undefined || value.length === 0) return null;
  const start = value[0] === "-" ? 1 : 0;
  if (start === value.length || value.length - start > 9) return null;
  const digits = value.slice(start);
  if (!/^[0-9]+$/.test(digits)) return null;
  const number = Number(value);
  return Number.isSafeInteger(number) ? number : null;
}

function exactKeys(args, required) {
  if (args === null) return false;
  const keys = Object.keys(args);
  if (keys.length !== required.length) return false;
  return required.every((key) => key in args);
}

function intKey(args, key) {
  return parseInteger(args[key]);
}

function commandOf(tokens) {
  return tokens.length === 0 ? null : tokens[0].toUpperCase();
}

module.exports = { splitTokens, parseArgs, parseInteger, exactKeys, intKey, commandOf };
