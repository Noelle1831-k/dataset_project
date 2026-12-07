"use strict";

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { command: null, code: "SYNTAX", args: {} };
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) return { command: null, code: "SYNTAX", args: {} };
  const args = {};
  for (const token of parts.slice(1)) {
    const split = token.split("=");
    if (split.length !== 2 || !split[0] || !split[1]) {
      return { command: null, code: "SYNTAX", args: {} };
    }
    if (Object.prototype.hasOwnProperty.call(args, split[0])) {
      return { command: null, code: "SYNTAX", args: {} };
    }
    args[split[0]] = split[1];
  }
  return { command, code: null, args };
}

function toInt(raw, low, high, fallback) {
  if (raw === undefined) {
    return fallback === undefined ? { value: null, code: "ARG" } : { value: fallback, code: null };
  }
  if (!/^-?[0-9]+$/.test(raw)) return { value: null, code: "TYPE" };
  const value = Number(raw);
  if (value < low || value > high) return { value: null, code: "RANGE" };
  return { value, code: null };
}

function readText(args, key, limit, required = true, fallback = null) {
  const raw = args[key];
  if (raw === undefined) {
    return required ? { value: null, code: "ARG" } : { value: fallback, code: null };
  }
  if (raw.length > limit) return { value: null, code: "RANGE" };
  if (!/^[A-Za-z0-9_-]+$/.test(raw)) return { value: null, code: "SYNTAX" };
  return { value: raw, code: null };
}

function hasUnknown(args, allowed) {
  return Object.keys(args).some((key) => !allowed.includes(key));
}

module.exports = { parseLine, toInt, readText, hasUnknown };
