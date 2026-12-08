"use strict";

// Token decoding and strict scalar validation for the line protocol.

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function parseLine(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0];
  if (!/^[A-Z]+$/.test(command)) {
    throw protocolError("SYNTAX");
  }
  const args = Object.create(null);
  for (const token of parts.slice(1)) {
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=")) {
      throw protocolError("SYNTAX");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!value || !/^[a-z0-9_]+$/.test(key)) {
      throw protocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw protocolError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function decodeInt(raw, low, high) {
  if (!/^-?[0-9]+$/.test(raw)) {
    throw protocolError("VALUE");
  }
  const value = Number(raw);
  if (!Number.isInteger(value) || value < low || value > high) {
    throw protocolError("RANGE");
  }
  return value;
}

function decodeText(raw, low, high) {
  if (raw.length < low || raw.length > high || !/^[A-Za-z0-9_-]+$/.test(raw)) {
    throw protocolError("VALUE");
  }
  return raw;
}

function requireKeys(args, names) {
  const actual = Object.keys(args);
  if (actual.length !== names.length) {
    throw protocolError("ARG");
  }
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(args, name)) {
      throw protocolError("ARG");
    }
  }
  return names.map((name) => args[name]);
}

function allowKeys(args, names) {
  for (const name of Object.keys(args)) {
    if (!names.includes(name)) {
      throw protocolError("ARG");
    }
  }
}

function optionalInt(args, name, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, name)) {
    return fallback;
  }
  return decodeInt(args[name], low, high);
}

module.exports = {
  protocolError,
  parseLine,
  decodeInt,
  decodeText,
  requireKeys,
  allowKeys,
  optionalInt,
};
