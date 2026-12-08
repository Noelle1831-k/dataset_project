"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseKeyValues(tokens) {
  const args = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
      throw new LexError("SYNTAX");
    }
    const key = pieces[0];
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = pieces[1];
  }
  return args;
}

function parseInteger(text, low, high) {
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (!/^[0-9]+$/.test(body)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (low !== undefined && value < low) throw new LexError("RANGE");
  if (high !== undefined && value > high) throw new LexError("RANGE");
  return value;
}

function requireKeys(args, required, optional = []) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("ARG");
    }
  }
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
}

function commandAndArgs(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0 || tokens[0].startsWith("#")) return null;
  return { command: tokens[0].toUpperCase(), args: parseKeyValues(tokens.slice(1)) };
}

module.exports = {
  LexError, tokenize, parseKeyValues, parseInteger, requireKeys, commandAndArgs,
};
