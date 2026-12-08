"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function splitCommand(tokens) {
  if (tokens.length === 0) return { command: "", args: [] };
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

const IDENT_CHARS = new Set("abcdefghijklmnopqrstuvwxyz0123456789_-".split(""));

function parseIdentifier(text, code = "ARG") {
  if (!text || text.length > 12) throw new CommandError(code);
  const lowered = text.toLowerCase();
  for (const ch of lowered) {
    if (!IDENT_CHARS.has(ch)) throw new CommandError(code);
  }
  return lowered;
}

function parseIntStrict(text, low, high, code = "ARG") {
  if (!/^[+-]?\d+$/.test(text || "")) throw new CommandError("TYPE");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new CommandError(code);
  return value;
}

function parseKeyValues(tokens, allowed) {
  const result = {};
  for (const token of tokens) {
    if (!token.includes("=")) throw new CommandError("SYNTAX");
    const splitAt = token.indexOf("=");
    const key = token.slice(0, splitAt).toLowerCase();
    const value = token.slice(splitAt + 1);
    if (value === "" || !allowed.has(key) || Object.prototype.hasOwnProperty.call(result, key)) {
      throw new CommandError("SYNTAX");
    }
    result[key] = value;
  }
  return result;
}

function requireArity(args, count) {
  if (args.length !== count) throw new CommandError("SYNTAX");
}

module.exports = { CommandError, tokenize, splitCommand, parseIdentifier, parseIntStrict, parseKeyValues, requireArity };
