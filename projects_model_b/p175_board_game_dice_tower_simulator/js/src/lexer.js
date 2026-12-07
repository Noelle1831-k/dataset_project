"use strict";

const MAX_INT = 2147483647;

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) {
    return null;
  }
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodeInt(text) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    return undefined;
  }
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0 || body.length > 10) {
    return undefined;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -MAX_INT || value > MAX_INT) {
    return undefined;
  }
  return value;
}

function splitPairs(tokens, allowed) {
  const pairs = {};
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      return { pairs: null, error: "SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    const raw = pieces[1];
    if (key.length === 0 || raw.length === 0 || !/^[a-zA-Z]+$/.test(key)) {
      return { pairs: null, error: "SYNTAX" };
    }
    if (!allowed.has(key)) {
      return { pairs: null, error: "ARG" };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, error: "SYNTAX" };
    }
    pairs[key] = raw;
  }
  return { pairs, error: null };
}

function decodeArgs(tokens, allowed) {
  const split = splitPairs(tokens, allowed);
  if (split.error) {
    return { values: null, error: split.error };
  }
  const values = {};
  for (const [key, raw] of Object.entries(split.pairs)) {
    const number = decodeInt(raw);
    if (number === undefined) {
      return { values: null, error: "ARG" };
    }
    values[key] = number;
  }
  return { values, error: null };
}

module.exports = { decodeArgs, decodeInt, splitPairs, tokenize };
