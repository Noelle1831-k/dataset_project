"use strict";

const ALLOWED = {
  REGISTER: ["id", "title", "priority", "duration", "window", "category", "status"],
  UPDATE: ["id", "title", "priority", "duration", "window", "category", "status"],
  REMOVE: ["id"], ROLLBACK: ["steps"],
  FILTER: ["category", "status", "priority", "priority_min", "priority_max", "window", "min_slack"],
  LEADERBOARD: ["metric", "k", "category", "status"], REPORT: [], EXIT: [], QUIT: [],
};

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parsePairs(parts) {
  const pairs = {};
  for (const token of parts) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq === token.length - 1 || token.indexOf("=", eq + 1) >= 0) {
      throw new ParseError("E_SYNTAX");
    }
    const key = token.slice(0, eq);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) throw new ParseError("E_SYNTAX");
    pairs[key] = token.slice(eq + 1);
  }
  return pairs;
}

function parseInteger(text, low = 0, high = 1000000000) {
  if (!/^\d+$/.test(text)) throw new ParseError("E_VALUE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new ParseError("E_VALUE");
  return value;
}

function parseWindow(text) {
  const parts = text.split("-");
  if (parts.length !== 2) throw new ParseError("E_VALUE");
  const start = parseInteger(parts[0], 0, 1440);
  const end = parseInteger(parts[1], 0, 1440);
  if (start >= end) throw new ParseError("E_VALUE");
  return [start, end];
}

function parseEnum(text, choices) {
  if (!choices.has(text)) throw new ParseError("E_VALUE");
  return text;
}

function parseTitle(text) {
  if (!/^[A-Za-z0-9_-]{1,24}$/.test(text)) throw new ParseError("E_VALUE");
  return text;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") return { command: null, pairs: {}, error: null };
  const command = parts[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(ALLOWED, command)) {
    return { command, pairs: {}, error: "E_SYNTAX" };
  }
  try {
    const pairs = parsePairs(parts.slice(1));
    const allowed = new Set(ALLOWED[command]);
    for (const key of Object.keys(pairs)) if (!allowed.has(key)) throw new ParseError("E_SYNTAX");
    return { command, pairs, error: null };
  } catch (exc) {
    return { command, pairs: {}, error: exc.code || "E_SYNTAX" };
  }
}

function need(pairs, ...keys) {
  for (const key of keys) if (!(key in pairs)) throw new ParseError("E_ARGS");
}

module.exports = { ALLOWED, ParseError, parsePairs, parseInteger, parseWindow, parseEnum,
  parseTitle, tokenize, need };
