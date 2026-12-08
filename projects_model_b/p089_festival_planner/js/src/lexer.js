"use strict";

const MAX_TOKEN = 64;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(text) {
  const tokens = text.trim().split(/\s+/);
  if (!tokens.length || !tokens[0]) {
    throw new ProtocolError("SYNTAX");
  }
  const command = tokens[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    throw new ProtocolError("COMMAND");
  }
  const args = {};
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    if (token.split("=").length !== 2) {
      throw new ProtocolError("SYNTAX");
    }
    const parts = token.split("=");
    const key = parts[0];
    const value = parts[1];
    if (!/^[a-z][a-z0-9_]*$/.test(key) || !value || value.length > MAX_TOKEN) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireArgs(parsed, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(parsed.args, key)) {
      throw new ProtocolError("ARG");
    }
  }
}

function rejectUnknown(parsed, allowed) {
  for (const key of Object.keys(parsed.args)) {
    if (!allowed.includes(key)) {
      throw new ProtocolError("ARG");
    }
  }
}

function parseIntArg(parsed, key, low, high) {
  const raw = parsed.args[key];
  if (typeof raw !== "string" || !/^[+-]?[0-9]+$/.test(raw)) {
    throw new ProtocolError("ARG");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("ARG");
  }
  return value;
}

module.exports = { ProtocolError, parseLine, requireArgs, rejectUnknown, parseIntArg };
