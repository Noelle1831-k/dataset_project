"use strict";

const EXIT_WORDS = ["EXIT", "QUIT"];
const COMMANDS = ["INIT", "MOVE", "COLLECT", "UNDO", "STATE",
  "QUERY", "SCORE", "STATS"];

function isBlank(line) {
  return line.trim().length === 0;
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseKeyvals(tokens) {
  const out = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(out, key)) {
      return null;
    }
    out[key] = raw;
  }
  return out;
}

function parseIntStrict(raw, low, high) {
  if (typeof raw !== "string" || !/^[+-]?\d+$/.test(raw)) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (low !== undefined && low !== null && value < low) {
    return null;
  }
  if (high !== undefined && high !== null && value > high) {
    return null;
  }
  return value;
}

function parseChoice(raw, allowed) {
  if (raw === undefined || raw === null) {
    return null;
  }
  for (let i = 0; i < allowed.length; i += 1) {
    if (raw === allowed[i] || raw.toUpperCase() === allowed[i].toUpperCase()) {
      return allowed[i];
    }
  }
  return null;
}

function rejectUnknownKeys(kv, allowed) {
  const keys = Object.keys(kv);
  for (let i = 0; i < keys.length; i += 1) {
    if (!allowed.includes(keys[i])) {
      return true;
    }
  }
  return false;
}

module.exports = {
  EXIT_WORDS, COMMANDS, isBlank, tokenize, splitCommand,
  parseKeyvals, parseIntStrict, parseChoice, rejectUnknownKeys,
};
