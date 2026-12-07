"use strict";

const COMMANDS = new Set([
  "REGISTER", "TRANSFORM", "REMOVE", "ROLLBACK",
  "INSPECT", "FILTER", "REPORT", "EXIT", "QUIT",
]);

function parseInteger(raw, low, high) {
  // Strict ASCII decimal grammar mirrors the Python and C decoders.
  if (typeof raw !== "string" || raw.length === 0 || raw.length > 19) {
    return null;
  }
  if (!/^-?\d+$/.test(raw)) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value === 0 ? 0 : value;
}

function parseLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return { command: null, args: null, error: null };
  }
  const pieces = stripped.split(/\s+/);
  const command = pieces[0].toUpperCase();
  if (!COMMANDS.has(command)) {
    return { command: null, args: null, error: "CMD" };
  }
  const args = {};
  for (let index = 1; index < pieces.length; index += 1) {
    const piece = pieces[index];
    const parts = piece.split("=");
    if (parts.length !== 2 || parts[0] === "" || parts[1] === "") {
      return { command: null, args: null, error: "SYNTAX" };
    }
    const key = parts[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { command: null, args: null, error: "SYNTAX" };
    }
    args[key] = parts[1];
  }
  return { command, args, error: null };
}

function requireKeys(args, allowed, required) {
  const allowedSet = new Set(allowed);
  for (const key of Object.keys(args)) {
    if (!allowedSet.has(key)) {
      return "ARG";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return "ARG";
    }
  }
  return null;
}

module.exports = { COMMANDS, parseInteger, parseLine, requireKeys };
