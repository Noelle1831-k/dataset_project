"use strict";

const COMMANDS = ["INDEX", "UPDATE", "REMOVE", "REPORT", "FILTER", "ROLLBACK", "EXIT", "QUIT"];
const DIGITS = new Set("0123456789".split(""));
const HEX = new Set("0123456789abcdef".split(""));
const KEY_CHARS = new Set("abcdefghijklmnopqrstuvwxyz_".split(""));

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function checkText(raw, allowed, lo, hi, code = "ERR ARG") {
  if (typeof raw !== "string" || raw.length < lo || raw.length > hi) throw new ProtocolError(code);
  for (const ch of raw) if (!allowed.has(ch)) throw new ProtocolError(code);
  return raw;
}

function parseUint(raw, lo, hi) {
  if (typeof raw !== "string" || raw.length === 0) throw new ProtocolError("ERR ARG");
  for (const ch of raw) if (!DIGITS.has(ch)) throw new ProtocolError("ERR ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) throw new ProtocolError("ERR RANGE");
  return value;
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") throw new ProtocolError("ERR EMPTY");
  const command = parts[0].toUpperCase();
  if (!COMMANDS.includes(command)) throw new ProtocolError("ERR SYNTAX");
  const fields = {};
  for (const token of parts.slice(1)) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new ProtocolError("ERR SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    if (![...key].every((ch) => KEY_CHARS.has(ch))) throw new ProtocolError("ERR SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new ProtocolError("ERR SYNTAX");
    fields[key] = token.slice(at + 1);
  }
  return { command, fields };
}

function requireOnly(fields, allowed) {
  for (const key of Object.keys(fields)) if (!allowed.includes(key)) throw new ProtocolError("ERR ARG");
  return fields;
}

module.exports = { COMMANDS, DIGITS, HEX, ProtocolError, checkText, parseUint, parseLine, requireOnly };
