"use strict";

const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { command: null, args: null, error: null };
  const command = parts[0];
  if (command.includes("=") || !ID_RE.test(command)) {
    return { command: null, args: null, error: "ERR SYNTAX" };
  }
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    if ((part.match(/=/g) || []).length !== 1) {
      return { command: null, args: null, error: "ERR SYNTAX" };
    }
    const equalAt = part.indexOf("=");
    const key = part.slice(0, equalAt);
    const value = part.slice(equalAt + 1);
    if (!key || !value || key in args) {
      return { command: null, args: null, error: "ERR SYNTAX" };
    }
    if (!ID_RE.test(key) || !ID_RE.test(value)) {
      return { command: null, args: null, error: "ERR SYNTAX" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function parseIntArg(args, key, required, fallback, low, high) {
  if (!(key in args)) {
    return required ? { value: null, error: "ERR ARG" } :
      { value: fallback, error: null };
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) return { value: null, error: "ERR ARG" };
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) return { value: null, error: "ERR RANGE" };
  if (low !== null && value < low) return { value: null, error: "ERR RANGE" };
  if (high !== null && value > high) return { value: null, error: "ERR RANGE" };
  return { value, error: null };
}

function requireKeys(args, allowed, required) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) return "ERR ARG";
  }
  for (const key of required) {
    if (!(key in args)) return "ERR ARG";
  }
  return null;
}

function readId(args, key, required) {
  if (!(key in args)) {
    return required ? { value: null, error: "ERR ARG" } :
      { value: null, error: null };
  }
  const raw = args[key];
  if (!ID_RE.test(raw) || raw.length > 32) {
    return { value: null, error: "ERR ARG" };
  }
  return { value: raw, error: null };
}

module.exports = { tokenize, parseIntArg, requireKeys, readId };
