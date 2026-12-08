"use strict";
// Strict token decoding shared by every JavaScript command handler.
class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const TOKEN_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^[+-]?[0-9]{1,18}$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;

function tokenizeLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw new ProtocolError("SYNTAX");
  }
  const command = parts[0];
  if (!TOKEN_RE.test(command) || command !== command.toUpperCase()) {
    throw new ProtocolError("SYNTAX");
  }
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    if ((part.match(/=/g) || []).length !== 1) {
      throw new ProtocolError("SYNTAX");
    }
    const [key, value] = part.split("=");
    if (!KEY_RE.test(key) || !value || !TOKEN_RE.test(value)) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("ARG");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function decodeInt(value, low, high) {
  if (typeof value !== "string" || !INT_RE.test(value)) {
    throw new ProtocolError("ARG");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new ProtocolError("RANGE");
  }
  return number;
}

function decodeEnum(value, allowed) {
  if (typeof value !== "string" || !allowed.includes(value)) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function checkKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      throw new ProtocolError("ARG");
    }
  }
  return pairs;
}

function requireKeys(pairs, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("ARG");
    }
  }
  return pairs;
}

module.exports = {
  ProtocolError, tokenizeLine, decodeInt, decodeEnum, checkKeys, requireKeys,
};
