"use strict";

class ParseError extends Error {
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

function decodeInt(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) {
    throw new ParseError("ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function decodeName(text, limit = 24) {
  if (!text || text.length > limit || !/^[a-z]+$/.test(text)) {
    throw new ParseError("ARG");
  }
  return text;
}

function splitFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      throw new ParseError("SYNTAX");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ParseError("ARG");
    }
    if (!/^[a-z0-9_]+$/.test(key)) {
      throw new ParseError("ARG");
    }
    fields[key] = value;
  }
  return fields;
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, fields: {} };
  }
  if (tokens[0] !== tokens[0].toUpperCase()) {
    throw new ParseError("SYNTAX");
  }
  return {
    command: tokens[0],
    fields: splitFields(tokens.slice(1)),
  };
}

module.exports = { ParseError, tokenize, decodeInt, decodeName, splitFields, parseLine };
