"use strict";
// Strict tokenization for the caption command protocol.

const MAX_TOKEN = 24;

function parsePairs(line) {
  const text = line.trim().split(/\s+/).filter(Boolean).join(" ");
  if (!text) return { cmd: "", pairs: {}, error: "SYNTAX" };
  const parts = text.split(" ");
  const cmd = parts[0];
  const pairs = {};
  for (const item of parts.slice(1)) {
    if (!item.includes("=")) return { cmd, pairs: {}, error: "SYNTAX" };
    const at = item.indexOf("=");
    const key = item.slice(0, at);
    const value = item.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { cmd, pairs: {}, error: "SYNTAX" };
    }
    pairs[key] = value;
  }
  return { cmd, pairs, error: "" };
}

function parseIntStrict(value, lo, hi) {
  if (!/^[+-]?\d+$/.test(value)) return { value: null, error: "ARG" };
  const number = Number(value);
  if (!Number.isSafeInteger(number)) return { value: null, error: "ARG" };
  if (number < lo || number > hi) return { value: null, error: "RANGE" };
  return { value: number, error: null };
}

function validTag(value, limit = MAX_TOKEN) {
  return typeof value === "string" && value.length > 0 &&
    value.length <= limit && /^[A-Za-z0-9_]+$/.test(value);
}

function requireKeys(pairs, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) return "ARG";
  }
  return null;
}

function onlyKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) return "ARG";
  }
  return null;
}

module.exports = { parsePairs, parseIntStrict, validTag, requireKeys, onlyKeys };
