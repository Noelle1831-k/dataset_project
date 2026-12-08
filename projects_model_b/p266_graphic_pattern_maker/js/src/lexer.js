"use strict";

const KEY_RE = /^[a-z][a-z0-9_]*$/;
const ID_RE = /^[a-z][a-z0-9_]{0,15}$/;
const INT_RE = /^-?[0-9]+$/;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) throw new CliError("ERR_SYNTAX");
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) throw new CliError("ERR_SYNTAX");
    const [key, value] = pieces;
    if (!KEY_RE.test(key) || value === "") throw new CliError("ERR_ARG");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("ERR_ARG");
    fields[key] = value;
  }
  return fields;
}

function decodeInt(text, low, high) {
  if (!INT_RE.test(text)) throw new CliError("ERR_ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new CliError("ERR_RANGE");
  return value;
}

function decodeId(text) {
  if (!ID_RE.test(text)) throw new CliError("ERR_ID");
  return text;
}

function decodeChoice(text, choices) {
  if (!choices.includes(text)) throw new CliError("ERR_ARG");
  return text;
}

function requireField(fields, key) {
  if (!(key in fields)) throw new CliError("ERR_ARG");
  return fields[key];
}

function rejectUnknown(fields, allowed) {
  if (Object.keys(fields).some((key) => !allowed.includes(key))) throw new CliError("ERR_ARG");
}

module.exports = { CliError, tokenize, parseFields, decodeInt, decodeId, decodeChoice, requireField, rejectUnknown };
