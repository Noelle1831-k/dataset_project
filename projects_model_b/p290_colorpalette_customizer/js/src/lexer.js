"use strict";

const MAX_LINE = 1024;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  // Return the command word plus raw key/value tokens, rejecting weak syntax.
  if (line.length > MAX_LINE) {
    throw new LexError("RANGE");
  }
  const words = line.trim().split(/\s+/);
  if (words.length === 1 && words[0] === "") {
    return { command: "", tokens: [] };
  }
  const command = words[0];
  const tokens = [];
  for (const word of words.slice(1)) {
    const at = word.indexOf("=");
    if (at <= 0 || at === word.length - 1 || word.indexOf("=", at + 1) !== -1) {
      throw new LexError("SYNTAX");
    }
    tokens.push({ key: word.slice(0, at), value: word.slice(at + 1) });
  }
  return { command, tokens };
}

function validateArgs(tokens, allowed) {
  // Unknown and repeated keys are both grammar errors.
  const permit = new Set(allowed);
  const result = {};
  for (const token of tokens) {
    if (!permit.has(token.key) || Object.prototype.hasOwnProperty.call(result, token.key)) {
      throw new LexError("SYNTAX");
    }
    result[token.key] = token.value;
  }
  return result;
}

function parseIntStrict(text) {
  // Reject partial parses such as "12x" instead of silently accepting a prefix.
  if (!/^-?[0-9]+$/.test(text)) {
    throw new LexError("BAD_ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseRange(text, low, high) {
  const value = parseIntStrict(text);
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function requireArgs(args, keys) {
  for (const key of keys) {
    if (args[key] === undefined) {
      throw new LexError("SYNTAX");
    }
  }
}

module.exports = { MAX_LINE, LexError, tokenize, validateArgs, parseIntStrict, parseRange, requireArgs };
