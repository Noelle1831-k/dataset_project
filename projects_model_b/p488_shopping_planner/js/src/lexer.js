"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parsePair(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) {
    throw new ProtocolError("SYNTAX");
  }
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (key.length > 12 || !/^[a-z]+$/.test(key)) {
    throw new ProtocolError("SYNTAX");
  }
  return [key, value];
}

function lexLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  if (parts.length > 7 || parts[0].length > 12 || !/^[A-Za-z]+$/.test(parts[0])) {
    throw new ProtocolError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const [key, value] = parsePair(parts[index]);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("SYNTAX");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

function decodeInt(pairs, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return fallback;
  }
  const raw = pairs[key];
  if (!/^[+-]?\d+$/.test(raw)) {
    throw new ProtocolError("ARG");
  }
  const value = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < -2147483648 || value > 2147483647) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function fieldToken(pairs, key) {
  const raw = pairs[key];
  if (typeof raw !== "string" || !/^[A-Za-z0-9_-]{1,32}$/.test(raw)) {
    throw new ProtocolError("ARG");
  }
  return raw;
}

function allowedKeys(pairs, names) {
  for (const key of Object.keys(pairs)) {
    if (!names.includes(key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

module.exports = {
  ProtocolError,
  lexLine,
  decodeInt,
  fieldToken,
  allowedKeys,
};
