"use strict";

// Tokenizer and bounds validators for the jam line protocol.

const MAX_ABS = 1000000000;
const SYNTAX = "SYNTAX";
const BAD_ARG = "BAD_ARG";

const ALLOWED = {
  REGISTER: ["id", "member", "instrument", "tempo", "bars", "level"],
  UPDATE: ["id", "field", "value"],
  REMOVE: ["id"],
  ROLLBACK: ["n"],
  FILTER: ["instrument", "minlevel", "maxtempo", "sort"],
  LEADERBOARD: ["k"],
  REPORT: [],
  INSPECT: ["id"],
  EXIT: [],
  QUIT: [],
};

const REQUIRED = {
  REGISTER: ["id", "member", "instrument", "tempo", "bars", "level"],
  UPDATE: ["id", "field", "value"],
  REMOVE: ["id"],
  ROLLBACK: ["n"],
  FILTER: ["instrument"],
  LEADERBOARD: ["k"],
  REPORT: [],
  INSPECT: ["id"],
  EXIT: [],
  QUIT: [],
};

const NAME_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const INT_PATTERN = /^[+-]?[0-9]{1,10}$/;

function isName(text) {
  return NAME_PATTERN.test(text);
}

function toInt(raw, low, high) {
  // Strict decimal decoding: no floats, no exponents, no whitespace.
  if (typeof raw !== "string" || !INT_PATTERN.test(raw)) {
    return { value: 0, error: BAD_ARG };
  }
  const value = Number(raw);
  if (value < -MAX_ABS || value > MAX_ABS) {
    return { value: 0, error: BAD_ARG };
  }
  if (value < low || value > high) {
    return { value: 0, error: BAD_ARG };
  }
  return { value, error: null };
}

function splitLine(line) {
  const text = String(line).trim();
  if (text === "") {
    return { cmd: null, tokens: [], error: null };
  }
  const tokens = text.split(/\s+/);
  const head = tokens[0];
  if (head.indexOf("=") !== -1) {
    return { cmd: null, tokens: [], error: SYNTAX };
  }
  return { cmd: head.toUpperCase(), tokens: tokens.slice(1), error: null };
}

function decodeArgs(tokens, allowed, required) {
  const args = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    const equals = token.indexOf("=");
    if (equals === -1) {
      return { args: null, error: SYNTAX };
    }
    const key = token.slice(0, equals).toLowerCase();
    const raw = token.slice(equals + 1);
    if (key === "" || raw === "") {
      return { args: null, error: BAD_ARG };
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { args: null, error: SYNTAX };
    }
    if (allowed.indexOf(key) === -1) {
      return { args: null, error: BAD_ARG };
    }
    args[key] = raw;
  }
  for (let i = 0; i < required.length; i += 1) {
    if (!Object.prototype.hasOwnProperty.call(args, required[i])) {
      return { args: null, error: BAD_ARG };
    }
  }
  return { args, error: null };
}

module.exports = { ALLOWED, REQUIRED, SYNTAX, BAD_ARG, isName, toInt, splitLine, decodeArgs };
