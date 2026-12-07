"use strict";

const MAX_LINE = 4096;
const COMMANDS = [
  "REGISTER", "MILESTONE", "UPDATE", "REPORT",
  "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT",
];

function makeError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function splitTokens(raw) {
  if (raw.length > MAX_LINE) throw makeError("SYNTAX");
  const trimmed = raw.trim();
  if (trimmed.length === 0) return [];
  return trimmed.split(/[ \t\f\v]+/).filter((part) => part.length > 0);
}

function decodeCommand(tokens) {
  if (tokens.length === 0) throw makeError("SYNTAX");
  const head = tokens[0].toUpperCase();
  if (!COMMANDS.includes(head)) throw makeError("UNKNOWN_CMD");
  return head;
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens.slice(1)) {
    const cut = token.indexOf("=");
    if (cut < 0) throw makeError("SYNTAX");
    const key = token.slice(0, cut).trim().toLowerCase();
    const value = token.slice(cut + 1).trim();
    if (!key || !value) throw makeError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw makeError("ARG");
    pairs[key] = value;
  }
  return pairs;
}

function decodeInt(pairs, key, lo, hi, fallback) {
  if (!(key in pairs)) {
    if (fallback === undefined) throw makeError("ARG");
    return fallback;
  }
  const text = pairs[key];
  if (!/^[+-]?[0-9]+$/.test(text)) throw makeError("ARG");
  const value = parseInt(text, 10);
  if (value < lo || value > hi) throw makeError("RANGE");
  return value;
}

function decodeWord(pairs, key, allowed, fallback) {
  if (!(key in pairs)) {
    if (fallback === undefined) throw makeError("ARG");
    return fallback;
  }
  const value = pairs[key].toLowerCase();
  if (!allowed.includes(value)) throw makeError("ARG");
  return value;
}

function rejectExtra(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw makeError("ARG");
  }
  return true;
}

module.exports = {
  COMMANDS,
  makeError,
  splitTokens,
  decodeCommand,
  decodePairs,
  decodeInt,
  decodeWord,
  rejectExtra,
};
