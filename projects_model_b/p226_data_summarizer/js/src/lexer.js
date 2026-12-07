"use strict";
const COMMANDS = new Set(["ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "SUMMARY", "LEADERBOARD"]);
const MUTATING = new Set(["ADD", "UPDATE", "REMOVE"]);

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitCommand(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (cmd === "EXIT" || cmd === "QUIT") return { cmd: "EXIT", args };
  if (!COMMANDS.has(cmd)) throw new ProtocolError("UNKNOWN_COMMAND");
  if (args.length > 8) throw new ProtocolError("SYNTAX");
  return { cmd, args };
}

function parseInteger(text, low, high, code) {
  if (typeof text !== "string" || !/^[0-9]{1,12}$/.test(text)) throw new ProtocolError(code);
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new ProtocolError(code);
  return value;
}

function parseOptions(args, allowed) {
  const options = {};
  const keys = new Set(allowed);
  for (const arg of args) {
    const at = arg.indexOf("=");
    if (at <= 0 || at !== arg.lastIndexOf("=") || at === arg.length - 1) {
      throw new ProtocolError("SYNTAX");
    }
    const key = arg.slice(0, at);
    const value = arg.slice(at + 1);
    if (!keys.has(key) || Object.prototype.hasOwnProperty.call(options, key)) {
      throw new ProtocolError("BAD_ARG");
    }
    options[key] = value;
  }
  return options;
}

module.exports = { ProtocolError, splitCommand, parseInteger, parseOptions, MUTATING };
