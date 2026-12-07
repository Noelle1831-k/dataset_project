"use strict";

const MAX_PAIRS = 8;
const MAX_VALUE = 40;

function isName(text, limit = 32) {
  if (!text || text.length > limit) return false;
  return /^[A-Za-z0-9_]+$/.test(text);
}

function isUint(text) {
  return /^\+?[0-9]+$/.test(text);
}

function tokenize(line) {
  const text = line.trim();
  if (!text) return { command: "", tokens: {}, error: null };
  const fields = text.split(/\s+/);
  const command = fields[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) return { command, tokens: {}, error: "SYNTAX" };
  if (fields.length - 1 > MAX_PAIRS) return { command, tokens: {}, error: "SYNTAX" };
  const tokens = {};
  for (let index = 1; index < fields.length; index += 1) {
    const field = fields[index];
    const split = field.split("=");
    if (split.length !== 2 || !isName(split[0], 24) || !split[1] || split[1].length > MAX_VALUE) {
      return { command, tokens: {}, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(tokens, split[0])) {
      return { command, tokens: {}, error: "SYNTAX" };
    }
    tokens[split[0]] = split[1];
  }
  return { command, tokens, error: null };
}

function decodeUint(tokens, key, minimum = 0, maximum = 1000000000, fallback = undefined) {
  const raw = tokens[key];
  if (raw === undefined) {
    if (fallback !== undefined) return fallback;
    throw new Error("missing " + key);
  }
  if (!isUint(raw)) throw new Error("bad integer " + key);
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    throw new Error("out of range " + key);
  }
  return value;
}

function allowedKeys(tokens, allowed) {
  return Object.keys(tokens).every((key) => allowed.has(key));
}

module.exports = { tokenize, decodeUint, allowedKeys, isName, isUint };
