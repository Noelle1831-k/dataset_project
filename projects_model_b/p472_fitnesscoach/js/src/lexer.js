"use strict";
const DIGITS = /^[0-9]+$/;
const KEY = /^[a-z]+$/;
const ID = /^[A-Za-z0-9]{1,12}$/;
const MAX_TOKENS = 12;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function lexLine(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS + 1) throw new CliError("TOO_MANY");
  const pairs = {};
  for (let i = 1; i < parts.length; i += 1) {
    const raw = parts[i];
    const at = raw.indexOf("=");
    if (at < 0 || at !== raw.lastIndexOf("=")) throw new CliError("SYNTAX");
    const key = raw.slice(0, at);
    const val = raw.slice(at + 1);
    if (!KEY.test(key)) throw new CliError("BAD_KEY");
    if (!val) throw new CliError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new CliError("DUP_KEY");
    pairs[key] = val;
  }
  return { command: parts[0], pairs };
}

function requireKeys(pairs, needed, optional = []) {
  for (const key of Object.keys(pairs)) {
    if (!needed.includes(key) && !optional.includes(key)) throw new CliError("BAD_KEY");
  }
  for (const key of needed) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) throw new CliError("MISSING");
  }
  return pairs;
}

function asInt(pairs, key, low, high) {
  const raw = pairs[key];
  if (!raw || raw.length > 9 || !DIGITS.test(raw)) throw new CliError("BAD_ARG");
  const num = Number.parseInt(raw, 10);
  if (num < low || num > high) throw new CliError("RANGE");
  return num;
}

function asId(pairs, key) {
  const raw = pairs[key];
  if (!ID.test(raw)) throw new CliError("BAD_ARG");
  return raw;
}

function asEnum(pairs, key, allowed) {
  const raw = pairs[key];
  if (!allowed.includes(raw)) throw new CliError("BAD_ARG");
  return raw;
}

module.exports = { CliError, MAX_TOKENS, lexLine, requireKeys, asInt, asId, asEnum };
