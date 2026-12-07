"use strict";
// Protocol tokenization, strict numeric decoding and field partitioning.

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseUint(raw, low, high) {
  if (raw === undefined || raw === null || !/^[0-9]+$/.test(raw)) {
    throw new CliError("BAD_ARGS");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CliError("BAD_ARGS");
  }
  return value;
}

function parseIdentifier(raw) {
  if (raw === undefined || raw.length < 1 || raw.length > 16) {
    throw new CliError("BAD_ARGS");
  }
  if (!/^[A-Za-z0-9_]+$/.test(raw)) {
    throw new CliError("BAD_ARGS");
  }
  return raw;
}

function partition(tokens) {
  const positionals = [];
  const fields = {};
  for (const token of tokens) {
    if (token.includes("=")) {
      const pieces = token.split("=");
      if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
        throw new CliError("SYNTAX");
      }
      if (Object.prototype.hasOwnProperty.call(fields, pieces[0])) {
        throw new CliError("SYNTAX");
      }
      fields[pieces[0]] = pieces[1];
    } else {
      if (Object.keys(fields).length > 0) {
        throw new CliError("SYNTAX");
      }
      positionals.push(token);
    }
  }
  return { positionals, fields };
}

function requireFields(fields, required) {
  for (const key of Object.keys(fields)) {
    if (!required.includes(key)) {
      throw new CliError("BAD_ARGS");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new CliError("SYNTAX");
    }
  }
}

module.exports = { CliError, tokenize, parseUint, parseIdentifier, partition, requireFields };
