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

function commandName(tokens) {
  if (tokens.length === 0) {
    throw new LexError("SYNTAX");
  }
  const command = tokens[0];
  if (!/^[A-Z]+$/.test(command)) {
    throw new LexError("SYNTAX");
  }
  return command;
}

function parseInteger(raw, low, high) {
  if (!/^(0|[1-9][0-9]*)$/.test(raw)) {
    throw new LexError("ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function parseFields(tokens, allowed) {
  const fields = {};
  tokens.forEach((token) => {
    const parts = token.split("=");
    if (parts.length !== 2 || !parts[0] || !parts[1]) {
      throw new LexError("SYNTAX");
    }
    const key = parts[0];
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = parts[1];
  });
  return fields;
}

function requireFields(fields, required) {
  required.forEach((key) => {
    if (typeof fields[key] === "undefined") {
      throw new LexError("SYNTAX");
    }
  });
}

function checkIdent(raw, maxLength, allowDash) {
  const pattern = allowDash ? /^[A-Za-z0-9_-]+$/ : /^[A-Za-z0-9_]+$/;
  if (raw.length < 1 || raw.length > maxLength || !pattern.test(raw)) {
    throw new LexError("SYNTAX");
  }
  return raw;
}

module.exports = {
  LexError,
  tokenize,
  commandName,
  parseInteger,
  parseFields,
  requireFields,
  checkIdent,
};
