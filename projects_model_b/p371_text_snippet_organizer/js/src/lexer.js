// Protocol tokenizer, primitive validation and stable error construction.
"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const KEY_RE = /^[a-z][a-z0-9_]*$/;
const TEXT_RE = /^[\x21-\x7e]+$/;
const COMMAND_RE = /^[A-Za-z][A-Za-z0-9_]*$/;
const INT_RE = /^[0-9]+$/;

function parseLine(line) {
  const tokens = line.trim().split(/\s+/);
  const command = tokens[0];
  if (!COMMAND_RE.test(command)) {
    throw new CommandError("SYNTAX");
  }
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const at = token.indexOf("=");
    if (at < 0) {
      throw new CommandError("SYNTAX");
    }
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!key || !value || !KEY_RE.test(key)) {
      throw new CommandError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CommandError("ARG");
    }
    args[key] = value;
  }
  return { command: command.toUpperCase(), args };
}

function parseIntArg(args, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return fallback;
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) {
    throw new CommandError("ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError("ARG");
  }
  return value;
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      throw new CommandError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CommandError("ARG");
    }
  }
}

function tokenText(value, low, high) {
  if (value.length < low || value.length > high || !TEXT_RE.test(value) ||
      /\s/.test(value)) {
    throw new CommandError("ARG");
  }
  return value;
}

module.exports = {
  CommandError,
  parseLine,
  parseIntArg,
  requireKeys,
  tokenText,
  TEXT_RE,
};
