"use strict";

const INT_RE = /^[+-]?[0-9]+$/;

function tokenize(line) {
  // Collapse arbitrary whitespace into protocol tokens.
  return line.trim().split(/\s+/).filter((tok) => tok !== "");
}

function splitVerb(tokens) {
  // First token is the verb; the rest are key=value arguments.
  if (tokens.length === 0) {
    return { verb: null, args: [] };
  }
  return { verb: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parsePairs(args) {
  // Decode key=value tokens into a plain object.
  const pairs = {};
  for (let i = 0; i < args.length; i += 1) {
    const tok = args[i];
    const at = tok.indexOf("=");
    if (at <= 0 || at === tok.length - 1) {
      return { pairs: null, error: "SYNTAX" };
    }
    const key = tok.slice(0, at).toLowerCase();
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, error: "SYNTAX" };
    }
    pairs[key] = tok.slice(at + 1);
  }
  return { pairs, error: null };
}

function asInt(raw) {
  // Strict integer decoder; rejects decimals, exponents and suffixes.
  if (typeof raw !== "string" || !INT_RE.test(raw)) {
    return { value: 0, error: "ARG" };
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) {
    return { value: 0, error: "ARG" };
  }
  return { value, error: null };
}

function asUpper(raw) {
  // Enum decoder returns uppercase tokens.
  if (typeof raw !== "string" || raw === "") {
    return { value: "", error: "ARG" };
  }
  return { value: raw.toUpperCase(), error: null };
}

function inRange(value, low, high) {
  // Inclusive bound check.
  return value >= low && value <= high;
}

function checkKeys(pairs, allowed) {
  // Reject keys the command does not declare.
  const keys = Object.keys(pairs);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) {
      return false;
    }
  }
  return true;
}

function requireKeys(pairs, required) {
  // Ensure mandatory keys are present.
  for (let i = 0; i < required.length; i += 1) {
    if (!Object.prototype.hasOwnProperty.call(pairs, required[i])) {
      return false;
    }
  }
  return true;
}

module.exports = {
  tokenize,
  splitVerb,
  parsePairs,
  asInt,
  asUpper,
  inRange,
  checkKeys,
  requireKeys,
};
