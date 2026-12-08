"use strict";

const MAX_TOKENS = 32;
const MAX_TOKEN_LEN = 64;
const OPERATORS = ["==", "!=", "<=", ">=", "<", ">", "="];

class DecodeError extends Error {
  constructor(code) {
    super(code);
    this.name = "DecodeError";
    this.code = code;
  }
}

function splitLine(line) {
  const text = String(line).trim();
  if (text.length === 0) return [];
  const tokens = text.split(/\s+/);
  if (tokens.length > MAX_TOKENS) throw new DecodeError("SYNTAX");
  for (const token of tokens) {
    if (token.length > MAX_TOKEN_LEN) throw new DecodeError("SYNTAX");
  }
  return tokens;
}

function parseInteger(text, low, high) {
  if (text === undefined || text === null || text === "") {
    throw new DecodeError("SYNTAX");
  }
  const source = String(text);
  const body = source[0] === "+" || source[0] === "-" ?
    source.slice(1) : source;
  if (!/^[0-9]+$/.test(body)) throw new DecodeError("SYNTAX");
  if (body.length > 18) throw new DecodeError("RANGE");
  const value = Number(source);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new DecodeError("RANGE");
  }
  return value;
}

function parseKv(token) {
  const parts = token.split("=");
  if (parts.length !== 2 || !parts[0] || !parts[1]) {
    throw new DecodeError("SYNTAX");
  }
  const key = parts[0].toLowerCase();
  if (!/^[a-z0-9_]+$/.test(key)) throw new DecodeError("SYNTAX");
  return { key, value: parts[1] };
}

function parseAssignments(tokens) {
  const values = [];
  const seen = new Set();
  for (const token of tokens) {
    const pair = parseKv(token);
    if (seen.has(pair.key)) throw new DecodeError("ARG");
    seen.add(pair.key);
    values.push(pair);
  }
  return values;
}

function parsePredicate(token) {
  let cut = -1;
  let found = null;
  for (const operator of OPERATORS) {
    const position = token.indexOf(operator);
    if (position > 0 && (cut < 0 || position < cut)) {
      cut = position;
      found = operator;
    }
  }
  if (found === null) throw new DecodeError("SYNTAX");
  const field = token.slice(0, cut).toLowerCase();
  const value = token.slice(cut + found.length);
  if (!field || !value) throw new DecodeError("SYNTAX");
  return { field, operator: found === "=" ? "==" : found, value };
}

function validId(trackId) {
  return /^[A-Za-z0-9_-]{1,16}$/.test(String(trackId));
}

function commandName(token) {
  return token ? String(token).toUpperCase() : "";
}

module.exports = {
  DecodeError, splitLine, parseInteger, parseAssignments,
  parsePredicate, validId, commandName,
};
