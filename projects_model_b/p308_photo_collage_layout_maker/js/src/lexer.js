"use strict";

// Line tokenizer and integer-first decoders for the collage protocol.
const MAX_TOKENS = 24;
const MAX_INT = 1000000000;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || raw.length === 0) {
    throw new ProtocolError("SYNTAX");
  }
  const start = raw[0] === "-" ? 1 : 0;
  if (start === raw.length) {
    throw new ProtocolError("SYNTAX");
  }
  let value = 0;
  for (let index = start; index < raw.length; index += 1) {
    const code = raw.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new ProtocolError("SYNTAX");
    }
    value = value * 10 + (code - 48);
    if (value > MAX_INT) {
      throw new ProtocolError("RANGE");
    }
  }
  if (raw[0] === "-") {
    value = -value;
  }
  if (low !== undefined && value < low) {
    throw new ProtocolError("RANGE");
  }
  if (high !== undefined && value > high) {
    throw new ProtocolError("RANGE");
  }
  return value;
}

function parseIdentifier(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 24) {
    throw new ProtocolError("BAD_ARG");
  }
  for (const ch of raw) {
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!(alpha || digit || ch === "_" || ch === "-")) {
      throw new ProtocolError("BAD_ARG");
    }
  }
  return raw;
}

function parsePair(raw, low, high) {
  if (typeof raw !== "string" || raw.indexOf("x") < 0 ||
      raw.indexOf("x") !== raw.lastIndexOf("x")) {
    throw new ProtocolError("SYNTAX");
  }
  const parts = raw.split("x");
  return [parseInteger(parts[0], low, high), parseInteger(parts[1], low, high)];
}

function parseLine(line) {
  const parts = splitLine(line);
  if (parts.length === 0) {
    return { command: null, fields: {} };
  }
  if (parts.length > MAX_TOKENS) {
    throw new ProtocolError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key.length === 0 || value.length === 0 ||
        Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function requireExact(fields, required, optional) {
  const allowed = new Set(required);
  for (const key of optional || []) {
    allowed.add(key);
  }
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

module.exports = {
  MAX_INT,
  ProtocolError,
  parseIdentifier,
  parseInteger,
  parseLine,
  parsePair,
  requireExact,
  splitLine,
};
