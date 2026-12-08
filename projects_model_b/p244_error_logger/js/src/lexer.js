"use strict";

const COMMANDS = new Set(["REGISTER", "UPDATE", "RESOLVE", "FILTER",
  "LEADERBOARD", "REPORT", "ROLLBACK", "INSPECT", "EXIT", "QUIT"]);
const NAME_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const MSG_CHARS = NAME_CHARS + ".:/";
const MAX_TOKENS = 9;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeName(value, limit = 24) {
  const text = String(value).trim().toUpperCase();
  if (!text || text.length > limit) throw new ParseError("ARG");
  for (const ch of text) if (!NAME_CHARS.includes(ch)) throw new ParseError("ARG");
  return text;
}

function decodeMessage(value) {
  const text = String(value).trim().toUpperCase();
  if (!text || text.length > 40) throw new ParseError("ARG");
  for (const ch of text) if (!MSG_CHARS.includes(ch)) throw new ParseError("ARG");
  return text;
}

function decodeInt(value, minimum = 0, maximum = 100000) {
  const text = String(value);
  if (!/^[0-9]{1,9}$/.test(text)) throw new ParseError("ARG");
  const number = parseInt(text, 10);
  if (number < minimum || number > maximum) throw new ParseError("RANGE");
  return number;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) return [null, {}];
  const parts = trimmed.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!COMMANDS.has(command)) throw new ParseError("UNKNOWN");
  if (parts.length > MAX_TOKENS) throw new ParseError("SYNTAX");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    if ((part.match(/=/g) || []).length !== 1) throw new ParseError("SYNTAX");
    const splitAt = part.indexOf("=");
    const key = part.slice(0, splitAt).toLowerCase();
    const value = part.slice(splitAt + 1);
    if (!key || value === "" || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ParseError("SYNTAX");
    }
    args[key] = value;
  }
  return [command, args];
}

function requireKeys(args, allowed, required = []) {
  const allowedSet = new Set(allowed);
  for (const key of Object.keys(args)) if (!allowedSet.has(key)) throw new ParseError("ARG");
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw new ParseError("ARG");
  }
}

module.exports = { ParseError, decodeInt, decodeMessage, decodeName, requireKeys, tokenize };
