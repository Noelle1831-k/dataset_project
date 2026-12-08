"use strict";

const ID_PATTERN = /^[a-z][a-z0-9_]{0,11}$/;
const INT_PATTERN = /^[0-9]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((token) => token !== "");
  if (parts.length === 0) {
    return { command: null, pairs: [] };
  }
  const command = parts[0].toUpperCase();
  const pairs = [];
  for (let index = 1; index < parts.length; index += 1) {
    const pieces = parts[index].split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      throw new LexError("SYNTAX");
    }
    pairs.push([pieces[0], pieces[1]]);
  }
  return { command, pairs };
}

function decodeArgs(pairs, allowed) {
  const args = {};
  for (const pair of pairs) {
    const key = pair[0];
    if (!allowed.has(key)) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = pair[1];
  }
  return args;
}

function decodeInt(text, low, high) {
  if (!INT_PATTERN.test(text)) {
    throw new LexError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeId(text) {
  if (!ID_PATTERN.test(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function decodeChoice(text, choices) {
  if (!choices.has(text)) {
    throw new LexError("ARG");
  }
  return text;
}

function requireKeys(args, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
  }
}

module.exports = {
  LexError,
  tokenize,
  decodeArgs,
  decodeInt,
  decodeId,
  decodeChoice,
  requireKeys,
};
