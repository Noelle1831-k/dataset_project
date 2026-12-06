"use strict";

const KINDS = ["GRUNT", "SWARM", "BRUTE", "ELITE"];
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

class CmdError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.name = "CmdError";
  }
}

function tokenize(line) {
  return line.split(/\s+/).filter((part) => part !== "");
}

function splitCommand(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: parts[0], args: parts.slice(1) };
}

function requireArity(args, expected) {
  if (args.length !== expected) {
    throw new CmdError("ARGS");
  }
  return true;
}

function parseInteger(text, low, high, code) {
  const errCode = code === undefined ? "ARGS" : code;
  if (!/^[+-]?[0-9]+$/.test(text)) {
    throw new CmdError(errCode);
  }
  const value = parseInt(text, 10);
  if (Number.isNaN(value) || value < low || value > high) {
    throw new CmdError(errCode);
  }
  return value;
}

function parseId(text) {
  if (text.length === 0 || text.length > 16) {
    throw new CmdError("ARGS");
  }
  for (const ch of text) {
    if (!ID_CHARS.includes(ch)) {
      throw new CmdError("ARGS");
    }
  }
  return text;
}

function parseKind(text) {
  if (!KINDS.includes(text)) {
    throw new CmdError("KIND");
  }
  return text;
}

function isKnownVerb(verb) {
  return ["INIT", "SPAWN", "ATTACK", "TICK", "UNDO", "LIST", "STATS", "QUIT"].includes(verb);
}

module.exports = {
  KINDS,
  CmdError,
  tokenize,
  splitCommand,
  requireArity,
  parseInteger,
  parseId,
  parseKind,
  isKnownVerb,
};
