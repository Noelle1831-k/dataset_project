"use strict";

const MAX_FIELDS = 24;
const MAX_KEY = 24;
const MAX_VALUE = 64;
const ID_ALPHABET = "abcdefghijklmnopqrstuvwxyz0123456789_-";
const WORD_ALPHABET =
  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  // Split into an upper-case command plus raw key/value pairs.
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw fail("SYNTAX");
  }
  if (parts.length > MAX_FIELDS + 1) {
    throw fail("SYNTAX");
  }
  const command = parts[0];
  if (!/^[A-Za-z]+$/.test(command) || command.length > 16) {
    throw fail("UNKNOWN_CMD");
  }
  const fields = [];
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const pieces = part.split("=");
    if (pieces.length !== 2) {
      throw fail("SYNTAX");
    }
    const key = pieces[0];
    const value = pieces[1];
    if (!key || !value || key.length > MAX_KEY || value.length > MAX_VALUE) {
      throw fail("SYNTAX");
    }
    fields.push([key.toLowerCase(), value]);
  }
  return { command: command.toUpperCase(), fields };
}

function fieldMap(fields) {
  // Fold pairs into a Map, rejecting repeated keys.
  const out = new Map();
  for (const [key, value] of fields) {
    if (out.has(key)) {
      throw fail("DUP_KEY");
    }
    out.set(key, value);
  }
  return out;
}

function parseIntStrict(text) {
  // Decode an optional-sign base-10 integer, rejecting anything else.
  const first = text.charAt(0);
  const body = first === "-" || first === "+" ? text.slice(1) : text;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    throw fail("TYPE");
  }
  if (body.length > 12) {
    throw fail("RANGE");
  }
  return Number(text);
}

function parseRange(text, low, high) {
  // Decode an integer and enforce an inclusive numeric range.
  const value = parseIntStrict(text);
  if (value < low || value > high) {
    throw fail("RANGE");
  }
  return value;
}

function parseWord(text, lowLen, highLen, alphabet, code) {
  // Validate a short token against a length range and alphabet.
  if (!text || text.length < lowLen || text.length > highLen) {
    throw fail(code);
  }
  for (const ch of text) {
    if (!alphabet.includes(ch)) {
      throw fail(code);
    }
  }
  return text;
}

function parseChoice(text, choices, code) {
  // Lower-case the token and require membership in a fixed set.
  const lowered = text.toLowerCase();
  if (!choices.includes(lowered)) {
    throw fail(code);
  }
  return lowered;
}

module.exports = {
  ID_ALPHABET,
  WORD_ALPHABET,
  LexError: Error,
  fail,
  tokenize,
  fieldMap,
  parseIntStrict,
  parseRange,
  parseWord,
  parseChoice,
};
