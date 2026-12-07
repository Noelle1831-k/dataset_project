"use strict";

const MAX_TOKENS = 10;
const MAX_LINE = 240;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.name = "ProtocolError";
    this.code = code;
  }
}

function parseInteger(raw) {
  if (!raw) throw new ProtocolError("TYPE");
  let body = raw;
  if (body[0] === "+") throw new ProtocolError("TYPE");
  if (body[0] === "-") body = body.slice(1);
  if (!body || body.length > 5 || /[^0-9]/.test(body)) {
    throw new ProtocolError("TYPE");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < -99999 || value > 99999) {
    throw new ProtocolError("RANGE");
  }
  return value;
}

function validName(text) {
  return typeof text === "string" && /^[A-Za-z0-9_]{1,16}$/.test(text);
}

function validKey(text) {
  return /^[a-z_]{1,12}$/.test(text);
}

function parseLine(line) {
  if (line.length > MAX_LINE) throw new ProtocolError("SYNTAX");
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return null;
  if (parts.length > MAX_TOKENS) throw new ProtocolError("SYNTAX");
  const head = parts[0];
  if (!/^[A-Za-z]+$/.test(head)) throw new ProtocolError("SYNTAX");
  const opts = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2) throw new ProtocolError("SYNTAX");
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!validKey(key) || key in opts || !value) {
      throw new ProtocolError("SYNTAX");
    }
    opts[key] = value;
  }
  return { command: head.toUpperCase(), opts };
}

function ensureOptions(opts, allowed, required = []) {
  for (const key of required) {
    if (!(key in opts)) throw new ProtocolError("ARG");
  }
  for (const key of Object.keys(opts)) {
    if (!allowed.includes(key)) throw new ProtocolError("ARG");
  }
}

function readInt(opts, key, low, high) {
  if (!(key in opts)) throw new ProtocolError("ARG");
  const value = parseInteger(opts[key]);
  if (value < low || value > high) throw new ProtocolError("RANGE");
  return value;
}

function readChoice(opts, key, choices, required = true) {
  if (!(key in opts)) {
    if (required) throw new ProtocolError("ARG");
    return undefined;
  }
  if (!choices.includes(opts[key])) throw new ProtocolError("ARG");
  return opts[key];
}

module.exports = {
  ProtocolError,
  MAX_TOKENS,
  MAX_LINE,
  parseInteger,
  validName,
  parseLine,
  ensureOptions,
  readInt,
  readChoice,
};
