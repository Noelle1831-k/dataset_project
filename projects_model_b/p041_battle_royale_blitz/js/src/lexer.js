"use strict";

const COMMANDS = ["INIT", "REGISTER", "ACT", "ZONE", "ROLLBACK", "QUERY", "EXIT", "QUIT"];
const COMMAND_RE = /^[A-Z][A-Z0-9_]*$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const INT_RE = /^[+-]?[0-9]{1,10}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!COMMAND_RE.test(command) || !COMMANDS.includes(command)) throw new LexError("SYNTAX");
  const args = {};
  for (const token of parts.slice(1)) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[1]) throw new LexError("SYNTAX");
    const [key, value] = pieces;
    if (!KEY_RE.test(key) || Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("SYNTAX");
    args[key] = value;
  }
  return { command, args };
}

function decodeInt(args, key, fallback = null, required = false) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("ARG");
    return fallback;
  }
  const raw = args[key];
  if (!INT_RE.test(raw)) throw new LexError("ARG");
  const value = parseInt(raw, 10);
  if (value < -2147483648 || value > 2147483647) throw new LexError("ARG");
  return value;
}

function decodeText(args, key, fallback = null, required = false) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) throw new LexError("ARG");
    return fallback;
  }
  const value = args[key];
  if (!value || value.startsWith("-")) throw new LexError("ARG");
  return value;
}

function ensureArgs(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("SYNTAX");
  }
}

module.exports = { LexError, parseLine, decodeInt, decodeText, ensureArgs };
