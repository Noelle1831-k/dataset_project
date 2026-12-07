"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const pieces = line.trim().split(/\s+/);
  if (pieces.length === 1 && pieces[0] === "") return { command: "", fields: {} };
  const command = pieces[0];
  const fields = {};
  for (const piece of pieces.slice(1)) {
    const split = piece.indexOf("=");
    if (split <= 0 || split === piece.length - 1) throw new ProtocolError("SYNTAX");
    const key = piece.slice(0, split);
    const value = piece.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new ProtocolError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function integerText(text) {
  if (typeof text !== "string" || text.length === 0) return false;
  return /^-?\d+$/.test(text);
}

function readInt(fields, key, low, high, fallback = null, required = false) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) throw new ProtocolError("SYNTAX");
    return fallback;
  }
  const text = fields[key];
  if (!integerText(text)) throw new ProtocolError("SYNTAX");
  const value = parseInt(text, 10);
  if (value < low || value > high) throw new ProtocolError("BAD_ARG");
  return value;
}

function enforceKeys(fields, allowed, required = null) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new ProtocolError("SYNTAX");
  }
  if (required !== null) {
    for (const key of required) {
      if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new ProtocolError("SYNTAX");
    }
  }
}

function textField(fields, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) throw new ProtocolError("SYNTAX");
    return null;
  }
  const value = fields[key];
  if (value.length === 0 || value.includes("|") || value.includes("=")) {
    throw new ProtocolError("BAD_ARG");
  }
  return value;
}

module.exports = { ProtocolError, tokenize, integerText, readInt, enforceKeys, textField };
