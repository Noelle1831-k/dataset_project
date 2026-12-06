"use strict";

class CommandError extends Error {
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

function validName(token) {
  return typeof token === "string" && /^[A-Za-z0-9_]{1,24}$/.test(token);
}

function parseInteger(token) {
  if (typeof token !== "string" || !/^[+-]?[0-9]+$/.test(token)) {
    throw new CommandError("SYNTAX");
  }
  const value = Number(token);
  if (!Number.isFinite(value) || Math.abs(value) > 1000000000) {
    throw new CommandError("RANGE");
  }
  return value;
}

function boundedInteger(token, low, high, code) {
  const value = parseInteger(token);
  const errorCode = code === undefined ? "RANGE" : code;
  if (value < low || value > high) {
    throw new CommandError(errorCode);
  }
  return value;
}

function requireCount(tokens, count) {
  if (tokens.length - 1 !== count) {
    throw new CommandError("ARGS");
  }
}

module.exports = {
  CommandError,
  tokenize,
  validName,
  parseInteger,
  boundedInteger,
  requireCount,
};
