"use strict";

const MAX_ARGS = 12;
const MAX_VALUE = 96;

class EngineError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const text = line.trim();
  if (!text) return { command: null, args: {} };
  const parts = text.split(/\s+/);
  if (parts.length > MAX_ARGS + 1) throw new EngineError("SYNTAX");
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new EngineError("SYNTAX");
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 1 || equals === token.length - 1) throw new EngineError("SYNTAX");
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (value.length > MAX_VALUE) throw new EngineError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new EngineError("SYNTAX");
    args[key] = value;
  }
  return { command, args };
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !text || text.length > 12) throw new EngineError("BAD_ARG");
  let start = 0;
  if (text[0] === "+" || text[0] === "-") start = 1;
  if (start === text.length) throw new EngineError("BAD_ARG");
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) throw new EngineError("BAD_ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new EngineError("BAD_ARG");
  return value;
}

function requireArgs(args, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw new EngineError("BAD_ARG");
  }
}

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new EngineError("UNKNOWN_ARG");
  }
}

module.exports = { EngineError, parseLine, parseInteger, rejectUnknown, requireArgs };
