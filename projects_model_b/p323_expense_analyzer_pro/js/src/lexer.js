"use strict";
// Line tokenizer with typed decoders for the expense protocol.

const VERBS = ["REGISTER", "UPDATE", "REMOVE", "BUDGET", "ROLLBACK", "REPORT",
  "LEADERBOARD", "EXIT", "QUIT"];
const CATEGORY_PATTERN = /^[a-z][a-z0-9_]{0,15}$/;
const NUMBER_PATTERN = /^[+-]?[0-9]{1,12}$/;

class TokenError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseVerb(tokens) {
  const verb = tokens[0].toUpperCase();
  if (!VERBS.includes(verb)) throw new TokenError("UNKNOWN_CMD");
  return verb;
}

function decodeInt(text, low, high, code) {
  if (typeof text !== "string" || !NUMBER_PATTERN.test(text)) throw new TokenError(code);
  const sign = text[0] === "-" ? -1 : 1;
  const digits = text.replace(/^[+-]/, "");
  const value = sign * parseInt(digits, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new TokenError(code);
  return value;
}

function decodeCategory(text) {
  if (typeof text !== "string" || !CATEGORY_PATTERN.test(text)) throw new TokenError("BAD_CATEGORY");
  return text;
}

function decodePair(token) {
  const at = token.indexOf("=");
  if (at <= 0) throw new TokenError("ARG_SHAPE");
  return [token.slice(0, at), token.slice(at + 1)];
}

function expectArity(tokens, count) {
  if (tokens.length !== count) throw new TokenError("ARG_COUNT");
}

module.exports = { TokenError, tokenize, parseVerb, decodeInt, decodeCategory, decodePair, expectArity };
