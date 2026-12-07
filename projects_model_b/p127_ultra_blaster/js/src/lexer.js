/* Tokenizer and strict scalar decoders for the command stream. */
"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const pieces = text.split(/\s+/);
  const command = pieces[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) {
    throw new LexError("ERR SYNTAX");
  }
  const args = Object.create(null);
  for (let i = 1; i < pieces.length; i += 1) {
    const piece = pieces[i];
    if ((piece.match(/=/g) || []).length !== 1) {
      throw new LexError("ERR SYNTAX");
    }
    const split = piece.split("=");
    const key = split[0].toLowerCase();
    const value = split[1];
    if (!key || !value || !/^[A-Za-z]+$/.test(key) || key in args) {
      throw new LexError("ERR SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function intArg(args, key, fallback, low, high) {
  const raw = args[key];
  if (raw === undefined) {
    return fallback;
  }
  if (!/^-[0-9]+$/.test(raw) && !/^[0-9]+$/.test(raw)) {
    throw new LexError("ERR ARG " + key);
  }
  const value = Number(raw);
  if (!Number.isInteger(value) || value < low || value > high) {
    throw new LexError("ERR ARG " + key);
  }
  return value;
}

function choiceArg(args, key, fallback, allowed) {
  const value = (args[key] === undefined ? fallback : args[key]).toLowerCase();
  if (!allowed.includes(value)) {
    throw new LexError("ERR ARG " + key);
  }
  return value;
}

function stringArg(args, key, fallback) {
  const value = args[key] === undefined ? fallback : args[key];
  if (!value) {
    throw new LexError("ERR ARG " + key);
  }
  return value;
}

function noExtraArgs(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("ERR ARG " + key);
    }
  }
}

module.exports = {
  LexError,
  tokenize,
  intArg,
  choiceArg,
  stringArg,
  noExtraArgs,
};
