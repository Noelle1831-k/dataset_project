"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return {
    command: tokens[0].toUpperCase(),
    args: tokens.slice(1),
  };
}

function requireArity(args, count) {
  return args.length === count;
}

module.exports = { tokenize, parseUint, parseCommand, requireArity };
