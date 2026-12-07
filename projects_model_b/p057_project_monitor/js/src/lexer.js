"use strict";

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenizeLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function decodeInt(token, low, high) {
  if (!/^[+-]?\d+$/.test(token)) {
    throw new CliError("INT");
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value)) {
    throw new CliError("INT");
  }
  if (value < low || value > high) {
    throw new CliError("RANGE");
  }
  return value;
}

function decodeId(token) {
  if (!token || token.length > 24 || !/^[A-Za-z0-9_-]+$/.test(token)) {
    throw new CliError("ID");
  }
  return token;
}

function decodePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) {
      throw new CliError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new CliError("FILTER_ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

function decodeEnum(token, choices) {
  const value = token.toLowerCase();
  if (!choices.includes(value)) {
    throw new CliError("VALUE");
  }
  return value;
}

module.exports = { CliError, tokenizeLine, decodeInt, decodeId, decodePairs, decodeEnum };
