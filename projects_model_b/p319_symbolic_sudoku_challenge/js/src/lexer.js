"use strict";
// Line tokenizer and typed command-argument decoder.
const COMMANDS = new Set(["INIT", "PLACE", "REMOVE", "HINT", "UNDO", "CHECK", "STATS", "QUIT", "EXIT"]);
const ARGUMENTS = {
  INIT: new Set(["DIFFICULTY"]), PLACE: new Set(["R", "C", "V"]),
  REMOVE: new Set(["R", "C"]), UNDO: new Set(["N"]), HINT: new Set(),
  CHECK: new Set(), STATS: new Set(), QUIT: new Set(), EXIT: new Set(),
};
const NUMERIC = new Set(["R", "C", "V", "N"]);
const DIFFICULTIES = new Set(["EASY", "MEDIUM", "HARD"]);

class LexError extends Error {
  constructor(code) { super(code); this.code = code; }
}

function tokenize(line) {
  return line.trim().toUpperCase().split(/\s+/).filter((part) => part.length > 0);
}

function decodeInt(raw) {
  if (!/^\d+$/.test(raw)) throw new LexError("ERR_ARG");
  return parseInt(raw, 10);
}

function parseRequest(line) {
  const parts = tokenize(line);
  if (parts.length === 0) throw new LexError("ERR_SYNTAX");
  const command = parts[0];
  if (!COMMANDS.has(command)) throw new LexError("ERR_UNKNOWN");
  const allowed = ARGUMENTS[command];
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const eq = token.indexOf("=");
    if (eq < 0) throw new LexError("ERR_SYNTAX");
    const key = token.slice(0, eq);
    const raw = token.slice(eq + 1);
    if (!allowed.has(key) || Object.prototype.hasOwnProperty.call(args, key) || raw.length === 0) {
      throw new LexError("ERR_SYNTAX");
    }
    if (NUMERIC.has(key)) args[key] = decodeInt(raw);
    else if (key === "DIFFICULTY") {
      if (!DIFFICULTIES.has(raw)) throw new LexError("ERR_ARG");
      args[key] = raw;
    } else args[key] = raw;
  }
  for (const key of allowed) {
    if (!Object.prototype.hasOwnProperty.call(args, key) && key !== "N") throw new LexError("ERR_MISSING");
  }
  if (command === "UNDO" && args.N === undefined) args.N = 1;
  return { command, args };
}

module.exports = { LexError, parseRequest, tokenize, decodeInt };
