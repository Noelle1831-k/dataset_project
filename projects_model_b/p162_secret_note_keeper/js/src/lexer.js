"use strict";

const ARITY = {
  ADD: 5,
  EDIT: 4,
  DELETE: 1,
  UNDO: 1,
  FIND: 4,
  SHOW: 1,
  REPORT: 2,
};
const MAX_TOKEN = 80;
const MAX_TOKENS = 12;

class LexError extends Error {}

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    throw new LexError("too many tokens");
  }
  for (const token of parts) {
    if (token.length > MAX_TOKEN) {
      throw new LexError("token too long");
    }
  }
  return parts;
}

function decodeInt(token) {
  if (!token || !/^[+-]?[0-9]+$/.test(token)) {
    throw new LexError("bad digit");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > 2147483647) {
    throw new LexError("number overflow");
  }
  return value;
}

function parseCommand(line) {
  const parts = tokenize(line);
  if (!parts.length) {
    return { command: null, args: [] };
  }
  const command = parts[0];
  const args = parts.slice(1);
  if (!Object.prototype.hasOwnProperty.call(ARITY, command)) {
    throw new LexError("unknown command");
  }
  if (args.length !== ARITY[command]) {
    throw new LexError("wrong arity");
  }
  return { command, args };
}

function tokenOk(token, limit) {
  if (!token || token.length > limit) {
    return false;
  }
  if (token.length >= 1) {
    let index = 0;
    while (index < token.length) {
      const code = token.charCodeAt(index);
      if (code < 32 || code > 126) {
        return false;
      }
      index += 1;
    }
  }
  return true;
}

module.exports = { ARITY, LexError, tokenize, decodeInt, parseCommand, tokenOk };
