"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return { verb: "", fields: Object.create(null), present: false };
  }
  const parts = text.split(/\s+/);
  const fields = Object.create(null);
  const verb = parts[0].toUpperCase();
  for (const token of parts.slice(1)) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!key || !value) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("ARG");
    }
    fields[key] = value;
  }
  return { verb, fields, present: true };
}

function textArg(fields, name, required = true, limit = 32) {
  if (fields[name] === undefined) {
    if (required) {
      throw new ProtocolError("ARG");
    }
    return null;
  }
  const value = fields[name];
  if (value.length > limit || !/^[A-Za-z0-9_-]+$/.test(value)) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function intArg(fields, name, low, high, required = true) {
  if (fields[name] === undefined) {
    if (required) {
      throw new ProtocolError("ARG");
    }
    return null;
  }
  const value = fields[name];
  if (!/^[0-9]+$/.test(value)) {
    throw new ProtocolError("ARG");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new ProtocolError("ARG");
  }
  return number;
}

function allowedArg(fields, name, allowed, required = true, fallback = null) {
  if (fields[name] === undefined) {
    if (required) {
      throw new ProtocolError("ARG");
    }
    return fallback;
  }
  const value = fields[name].toLowerCase();
  if (!allowed.includes(value)) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new ProtocolError("ARG");
    }
  }
}

module.exports = { ProtocolError, tokenize, textArg, intArg, allowedArg, rejectUnknown };
