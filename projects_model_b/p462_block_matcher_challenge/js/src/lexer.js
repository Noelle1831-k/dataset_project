"use strict";

const INT_PATTERN = /^-?[0-9]+$/;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function decodeFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) {
      throw new CliError("ERR ARGS");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!key || !value || fields[key] !== undefined) {
      throw new CliError("ERR ARGS");
    }
    fields[key] = value;
  }
  return fields;
}

function decodeInt(text, low, high) {
  if (!INT_PATTERN.test(text)) {
    throw new CliError("ERR ARGS");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CliError("ERR RANGE");
  }
  return value;
}

function requireFields(fields, names) {
  const keys = Object.keys(fields);
  if (keys.length !== names.length) {
    throw new CliError("ERR ARGS");
  }
  for (const name of names) {
    if (fields[name] === undefined) {
      throw new CliError("ERR ARGS");
    }
  }
  return names.map((name) => fields[name]);
}

function requireNoFields(tokens) {
  if (tokens.length > 1) {
    throw new CliError("ERR ARGS");
  }
}

module.exports = {
  CliError,
  tokenize,
  decodeFields,
  decodeInt,
  requireFields,
  requireNoFields,
};
