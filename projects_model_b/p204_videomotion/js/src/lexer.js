"use strict";

const MAX_TOKEN_LEN = 96;
const MAX_INT_DIGITS = 12;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

class ProtocolError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail === undefined ? "" : detail;
  }
}

function parseLine(line) {
  const parts = line
    .trim()
    .split(/\s+/)
    .filter((part) => part.length > 0);
  if (parts.length === 0) {
    return { cmd: "", tokens: [] };
  }
  if (parts[0].length > MAX_TOKEN_LEN) {
    throw new ProtocolError("SYNTAX");
  }
  const tokens = [];
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const at = part.indexOf("=");
    if (at < 0 || part.indexOf("=", at + 1) >= 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = part.slice(0, at);
    const value = part.slice(at + 1);
    if (!key || !value || key.length > MAX_TOKEN_LEN) {
      throw new ProtocolError("SYNTAX");
    }
    tokens.push([key.toLowerCase(), value]);
  }
  return { cmd: parts[0].toUpperCase(), tokens };
}

function decodeArgs(tokens, required, optional) {
  const allowed = new Set(required);
  (optional || []).forEach((key) => allowed.add(key));
  const args = {};
  for (const [key, value] of tokens) {
    if (!allowed.has(key)) {
      throw new ProtocolError("ARG", key);
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError("SYNTAX");
    }
    args[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError("ARG", key);
    }
  }
  return args;
}

function parseIntStrict(text, lo, hi) {
  const signed = text.startsWith("+") || text.startsWith("-");
  const body = signed ? text.slice(1) : text;
  if (body.length === 0 || body.length > MAX_INT_DIGITS) {
    throw new ProtocolError("ARG", text);
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw new ProtocolError("ARG", text);
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) {
    throw new ProtocolError("RANGE", text);
  }
  return value;
}

function parseClipId(text) {
  if (text.length < 1 || text.length > 32 || !ID_PATTERN.test(text)) {
    throw new ProtocolError("ARG", text);
  }
  return text;
}

module.exports = { ProtocolError, parseLine, decodeArgs, parseIntStrict, parseClipId };
