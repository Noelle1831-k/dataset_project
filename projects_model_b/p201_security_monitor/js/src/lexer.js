"use strict";

const PROTOCOLS = ["icmp", "tcp", "udp"];
const ID_MAX = 16;
const BYTES_MAX = 1000000000;
const PORT_MIN = 1;
const PORT_MAX = 65535;
const DIGITS = /^[0-9]+$/;
const ID_CHARS = /^[A-Za-z0-9_-]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new LexError("SYNTAX");
    }
    const key = pieces[0].trim().toLowerCase();
    const value = pieces[1];
    if (!key || !value) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("BAD_ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

function requireKeys(pairs, required, optional) {
  const allowed = required.concat(optional || []);
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      throw new LexError("BAD_ARG");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new LexError("SYNTAX");
    }
  }
}

function parseDecimal(value, low, high) {
  if (!value || value[0] === "+" || value[0] === "-" || !DIGITS.test(value)) {
    throw new LexError("BAD_ARG");
  }
  const number = parseInt(value, 10);
  if (!Number.isFinite(number) || number < low || number > high) {
    throw new LexError("BAD_ARG");
  }
  return number;
}

function validateId(value) {
  if (!value || value.length > ID_MAX || !ID_CHARS.test(value)) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function validateIp(value) {
  const parts = value.split(".");
  if (parts.length !== 4) {
    throw new LexError("BAD_ARG");
  }
  for (const part of parts) {
    if (!part || part.length > 3 || !DIGITS.test(part) || parseInt(part, 10) > 255) {
      throw new LexError("BAD_ARG");
    }
  }
  return value;
}

function validateProto(value) {
  const proto = value.toLowerCase();
  if (!PROTOCOLS.includes(proto)) {
    throw new LexError("BAD_ARG");
  }
  return proto;
}

function validatePort(value) {
  return parseDecimal(value, PORT_MIN, PORT_MAX);
}

function validateBytes(value) {
  return parseDecimal(value, 0, BYTES_MAX);
}

module.exports = {
  PROTOCOLS,
  LexError,
  splitTokens,
  parsePairs,
  requireKeys,
  parseDecimal,
  validateId,
  validateIp,
  validateProto,
  validatePort,
  validateBytes,
};
