"use strict";

const WORD_RE = /^[A-Za-z0-9_-]+$/;
const INT_RE = /^[+-]?[0-9]+$/;

class ProtocolError extends Error {
  constructor(code, message) {
    super(message);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseWord(text, maximum = 24) {
  if (typeof text !== "string" || text.length > maximum || !WORD_RE.test(text)) {
    throw new ProtocolError("SYNTAX", "bad word token");
  }
  return text;
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    throw new ProtocolError("ARG", "bad integer");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    throw new ProtocolError("ARG", "integer overflow");
  }
  if (value < low || value > high) {
    throw new ProtocolError("ARG", "integer out of bounds");
  }
  return value;
}

function parseEnum(text, allowed) {
  if (typeof text !== "string") {
    throw new ProtocolError("ARG", "missing option");
  }
  const value = text.toLowerCase();
  if (!allowed.includes(value)) {
    throw new ProtocolError("ARG", "unsupported option");
  }
  return value;
}

function parseOption(token, allowed) {
  const split = token.indexOf("=");
  if (split < 0) {
    throw new ProtocolError("SYNTAX", "expected key=value");
  }
  const key = token.slice(0, split).toLowerCase();
  const value = token.slice(split + 1);
  if (!key || !value || !allowed.includes(key)) {
    throw new ProtocolError("SYNTAX", "unknown option");
  }
  return { key, value };
}

module.exports = {
  ProtocolError, tokenize, parseWord, parseInteger, parseEnum, parseOption,
};
