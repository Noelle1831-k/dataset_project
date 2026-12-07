"use strict";

// Lexical decoding and validation shared by every command handler.
const MAX_ABS = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || !/^-[0-9]+$|^[0-9]+$/.test(token)) {
    return { value: null, error: "ERR TYPE" };
  }
  const numeric = Number(token);
  if (!Number.isSafeInteger(numeric) || numeric < -MAX_ABS || numeric > MAX_ABS) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value: numeric, error: null };
}

function validId(token) {
  return typeof token === "string" && /^[A-Za-z0-9_-]{1,16}$/.test(token);
}

function exactArity(tokens, expected) {
  return tokens.length === expected;
}

function arityBetween(tokens, low, high) {
  return tokens.length >= low && tokens.length <= high;
}

function decodeRequired(tokens) {
  const values = [];
  for (let index = 0; index < tokens.length; index += 1) {
    const decoded = parseInteger(tokens[index]);
    if (decoded.error !== null) {
      return { values: null, error: decoded.error };
    }
    values.push(decoded.value);
  }
  return { values, error: null };
}

module.exports = { tokenize, parseInteger, validId, exactArity, arityBetween, decodeRequired };
