"use strict";

const MAX_TOKENS = 12;
const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z][A-Za-z0-9_]{1,15}$/;

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { ok: true, verb: null, args: {} };
  }
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    return { ok: false, code: "ERR SYNTAX" };
  }
  const verb = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(verb)) {
    return { ok: false, code: "ERR SYNTAX" };
  }
  const args = Object.create(null);
  for (const token of parts.slice(1)) {
    if (token.indexOf("=") < 1 || token.split("=").length !== 2) {
      return { ok: false, code: "ERR SYNTAX" };
    }
    const pieces = token.split("=");
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (key.length === 0 || value.length === 0 || key in args) {
      return { ok: false, code: "ERR SYNTAX" };
    }
    args[key] = value;
  }
  return { ok: true, verb, args };
}

function ensureKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      return "ERR SYNTAX";
    }
  }
  return null;
}

function readText(args, key, required = true, fallback = null) {
  if (!(key in args)) {
    return required ? { ok: false, code: "ERR ARG" } : { ok: true, value: fallback };
  }
  const value = args[key];
  return value.length > 0 ? { ok: true, value } : { ok: false, code: "ERR ARG" };
}

function readInt(args, key, low, high, required = true, fallback = null) {
  if (!(key in args)) {
    return required ? { ok: false, code: "ERR ARG" } : { ok: true, value: fallback };
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) {
    return { ok: false, code: "ERR ARG" };
  }
  const value = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { ok: false, code: "ERR ARG" };
  }
  return { ok: true, value };
}

function readEnum(args, key, choices, required = true, fallback = null) {
  if (!(key in args)) {
    return required ? { ok: false, code: "ERR ARG" } : { ok: true, value: fallback };
  }
  const value = args[key].toUpperCase();
  if (!choices.includes(value)) {
    return { ok: false, code: "ERR ARG" };
  }
  return { ok: true, value };
}

function readCallsign(args, key = "unit") {
  if (!(key in args)) {
    return { ok: false, code: "ERR ARG" };
  }
  const raw = args[key];
  if (!ID_RE.test(raw)) {
    return { ok: false, code: "ERR ARG" };
  }
  return { ok: true, value: raw.toUpperCase() };
}

module.exports = { parseLine, ensureKeys, readText, readInt, readEnum, readCallsign };
