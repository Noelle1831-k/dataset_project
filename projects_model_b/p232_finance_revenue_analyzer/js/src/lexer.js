"use strict";

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) throw new CliError("SYNTAX");
  const command = parts[0].toUpperCase();
  if (!/^[A-Z_]+$/.test(command)) throw new CliError("SYNTAX");
  const args = {};
  for (const token of parts.slice(1)) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1] || pieces[0] in args) {
      throw new CliError("SYNTAX");
    }
    args[pieces[0]] = pieces[1];
  }
  return { command, args };
}

function checkArgs(args, allowed, required = []) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new CliError("SYNTAX");
  }
  for (const key of required) {
    if (!(key in args)) throw new CliError("ARG");
  }
}

function decodeInt(text, low, high) {
  if (!/^-?\d+$/.test(text)) throw new CliError("ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new CliError("RANGE");
  return value;
}

module.exports = { CliError, tokenize, checkArgs, decodeInt };
