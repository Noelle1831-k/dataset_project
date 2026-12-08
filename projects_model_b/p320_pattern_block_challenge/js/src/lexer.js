"use strict";
// Strict command tokenizer and typed decoders for the puzzle protocol.

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const ALLOWED = {
  INIT: ["level"],
  PLACE: ["id", "kind", "rot", "row", "col"],
  MOVE: ["id", "row", "col", "rot"],
  REMOVE: ["id"],
  UNDO: ["steps"],
  REPORT: ["kind", "status", "sort", "limit", "hint"],
  EXIT: [],
  QUIT: [],
};

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(ALLOWED, command)) {
    throw new LexError("CMD");
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    if (!item.includes("=")) throw new LexError("ARG");
    const splitAt = item.indexOf("=");
    const key = item.slice(0, splitAt).toLowerCase();
    const value = item.slice(splitAt + 1);
    if (key.length === 0 || value.length === 0) throw new LexError("ARG");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("ARG");
    args[key] = value;
  }
  for (const key of Object.keys(args)) {
    if (!ALLOWED[command].includes(key)) throw new LexError("ARG");
  }
  return { command, args };
}

function decodeInt(text) {
  if (!/^-?[0-9]+/.test(text) || !/^-?[0-9]+$/.test(text)) throw new LexError("TYPE");
  return Number.parseInt(text, 10);
}

function needInt(args, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (fallback === undefined) throw new LexError("ARG");
    return fallback;
  }
  return decodeInt(args[key]);
}

function needText(args, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (fallback === undefined) throw new LexError("ARG");
    return fallback;
  }
  return args[key].toLowerCase();
}

function needEnum(args, key, allowed, fallback) {
  const value = needText(args, key, fallback);
  if (!allowed.includes(value)) throw new LexError("TYPE");
  return value;
}

function noArgs(args) {
  if (Object.keys(args).length > 0) throw new LexError("ARG");
}

module.exports = { LexError, tokenize, decodeInt, needInt, needText, needEnum, noArgs };
