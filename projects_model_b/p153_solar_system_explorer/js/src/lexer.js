"use strict";

const MAX_ARGS = 16;
const MAX_LINE = 512;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const CMD_RE = /^[A-Z][A-Z0-9_]*$/;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(raw) {
  const line = raw.trim();
  if (line.length === 0) {
    return { command: null, args: {} };
  }
  if (line.length > MAX_LINE) {
    throw new CliError("ERR ARG");
  }
  const tokens = line.split(/\s+/);
  const command = tokens[0];
  if (!CMD_RE.test(command)) {
    throw new CliError("ERR SYNTAX");
  }
  const args = {};
  for (const token of tokens.slice(1)) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw new CliError("ERR SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!KEY_RE.test(key)) {
      throw new CliError("ERR SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CliError("ERR DUPLICATE");
    }
    if (Object.keys(args).length >= MAX_ARGS) {
      throw new CliError("ERR ARG");
    }
    args[key] = value;
  }
  return { command, args };
}

function parseInteger(text, low = 0, high = 10000000000) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    throw new CliError("ERR ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CliError("ERR ARG");
  }
  return value;
}

function requireArg(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw new CliError("ERR ARG");
  }
  return args[key];
}

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new CliError("ERR ARG");
    }
  }
}

module.exports = { CliError, parseLine, parseInteger, requireArg, rejectUnknown };
