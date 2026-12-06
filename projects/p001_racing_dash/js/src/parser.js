"use strict";

class DashError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIntToken(token) {
  if (!token) {
    return false;
  }
  return /^[+-]?[0-9]+$/.test(token);
}

function parseRanged(token, lo, hi) {
  if (!isIntToken(token)) {
    throw new DashError("ERR SYNTAX");
  }
  const value = parseInt(token, 10);
  if (value < lo || value > hi) {
    throw new DashError("ERR RANGE");
  }
  return value;
}

function needArgs(args, count) {
  if (args.length < count || args.length > count) {
    throw new DashError("ERR ARG");
  }
}

function parseCommand(args) {
  if (!args || args.length === 0) {
    throw new DashError("ERR SYNTAX");
  }
  return args[0];
}

module.exports = {
  DashError,
  tokenize,
  isIntToken,
  parseRanged,
  needArgs,
  parseCommand,
};
