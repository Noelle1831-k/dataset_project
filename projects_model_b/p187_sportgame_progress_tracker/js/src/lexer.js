"use strict";

const MAX_TOKENS = 5;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validId(text) {
  return typeof text === "string" && /^[A-Za-z0-9_-]{1,16}$/.test(text);
}

function decodeInt(text) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    throw new ProtocolError("ARG");
  }
  return parseInt(text, 10);
}

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  if (parts.length < 1 || parts.length > MAX_TOKENS) {
    throw new ProtocolError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  const params = {};
  for (let index = 1; index < parts.length; index += 1) {
    const pair = parts[index].split("=");
    if (pair.length !== 2 || pair[0].length === 0 || pair[1].length === 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pair[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ProtocolError("SYNTAX");
    }
    params[key] = pair[1];
  }
  return [command, params];
}

function requireExact(params, keys) {
  const actual = Object.keys(params).sort();
  const expected = Array.from(keys).sort();
  if (actual.length !== expected.length) {
    throw new ProtocolError("SYNTAX");
  }
  for (let index = 0; index < expected.length; index += 1) {
    if (actual[index] !== expected[index]) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

function requireOptional(params, required, optional) {
  const actual = Object.keys(params);
  const allowed = new Set(Array.from(required).concat(Array.from(optional)));
  for (const key of actual) {
    if (!allowed.has(key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

function readId(value) {
  if (!validId(value)) {
    throw new ProtocolError("ID");
  }
  return value;
}

function readBounded(value, low, high) {
  const number = decodeInt(value);
  if (number < low || number > high) {
    throw new ProtocolError("ARG");
  }
  return number;
}

module.exports = {
  ProtocolError,
  validId,
  decodeInt,
  parseLine,
  requireExact,
  requireOptional,
  readId,
  readBounded,
};
