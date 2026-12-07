"use strict";

const MAX_LINE = 400;
const MAX_ARGS = 8;
const VERBS = [
  "INIT", "RECRUIT", "MARCH", "FORTIFY", "TICK", "ROLLBACK",
  "INSPECT", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT",
];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeInt(raw) {
  if (!raw || !/^[+-]?\d{1,12}$/.test(raw)) throw new LexError("BAD_ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || Math.abs(value) > 2000000000) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function parseLine(raw) {
  const line = String(raw).trim();
  if (!line) throw new LexError("EMPTY");
  if (line.length > MAX_LINE) throw new LexError("TOO_LONG");
  const parts = line.split(/\s+/);
  const verb = parts[0].toUpperCase();
  if (!VERBS.includes(verb)) throw new LexError("UNKNOWN_CMD");
  const args = {};
  for (const token of parts.slice(1)) {
    const eq = token.indexOf("=");
    if (eq < 0) throw new LexError("BAD_TOKEN");
    const key = token.slice(0, eq).toLowerCase();
    const value = token.slice(eq + 1);
    if (!key || !value) throw new LexError("BAD_ARG");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("DUP_KEY");
    if (Object.keys(args).length >= MAX_ARGS) throw new LexError("TOO_MANY_ARGS");
    args[key] = value;
  }
  return { verb, args };
}

function intArg(args, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("MISSING_ARG");
  const value = decodeInt(args[key]);
  if (value < low || value > high) throw new LexError("BAD_ARG");
  return value;
}

function tokenArg(args, key, allowed) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("MISSING_ARG");
  const value = args[key].toUpperCase();
  if (!allowed.includes(value)) throw new LexError("BAD_ARG");
  return value;
}

module.exports = { LexError, parseLine, intArg, tokenArg, MAX_LINE, VERBS };
