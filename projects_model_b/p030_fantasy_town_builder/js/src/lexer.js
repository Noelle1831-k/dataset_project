"use strict";

const COMMANDS = new Set(["INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP",
  "REPORT", "UNDO", "EXIT", "QUIT"]);
const TYPES = new Set(["shop", "tavern", "tower", "park", "shrine"]);

function splitLine(raw) {
  const text = String(raw).trim();
  if (text.length === 0) {
    return { command: null, tokens: [] };
  }
  const parts = text.split(/\s+/);
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const cut = token.indexOf("=");
    if (cut <= 0 || cut === token.length - 1) {
      return { pairs: null, error: "ERR SYNTAX" };
    }
    const key = token.slice(0, cut);
    const value = token.slice(cut + 1);
    if (!/^[A-Za-z]+$/.test(key)) {
      return { pairs: null, error: "ERR SYNTAX" };
    }
    const lower = key.toLowerCase();
    if (Object.prototype.hasOwnProperty.call(pairs, lower)) {
      return { pairs: null, error: "ERR SYNTAX" };
    }
    pairs[lower] = value;
  }
  return { pairs, error: null };
}

function decodeInt(value) {
  if (value === undefined || value === null) {
    return null;
  }
  const text = String(value);
  if (!/^-?\d+$/.test(text) || text.replace(/^-/, "").length > 12) {
    return null;
  }
  const number = Number.parseInt(text, 10);
  return Number.isSafeInteger(number) ? number : null;
}

function decodeId(value) {
  if (value === undefined || !/^[A-Za-z0-9_]{1,12}$/.test(String(value))) {
    return null;
  }
  return String(value);
}

function decodeType(value) {
  if (value === undefined) {
    return null;
  }
  const lowered = String(value).toLowerCase();
  return TYPES.has(lowered) ? lowered : null;
}

function getArg(pairs, name) {
  if (!Object.prototype.hasOwnProperty.call(pairs, name)) {
    return { value: null, error: "ERR ARG_MISSING key=" + name };
  }
  return { value: pairs[name], error: null };
}

function rejectExtra(pairs, allowed) {
  for (const key of Object.keys(pairs).sort()) {
    if (!allowed.has(key)) {
      return "ERR UNKNOWN_ARG key=" + key;
    }
  }
  return null;
}

module.exports = {
  COMMANDS, TYPES, splitLine, decodePairs, decodeInt, decodeId, decodeType,
  getArg, rejectExtra,
};
