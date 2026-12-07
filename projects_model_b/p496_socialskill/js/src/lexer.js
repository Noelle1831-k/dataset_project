"use strict";

const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9_-]{1,24}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,32}$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parsePairs(tokens, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  const out = {};
  for (const token of tokens) {
    const splitAt = token.indexOf("=");
    if (splitAt < 0) throw new ProtocolError("ARGS");
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (!key || !value || !allowed.has(key) || Object.prototype.hasOwnProperty.call(out, key)) {
      throw new ProtocolError("ARGS");
    }
    out[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(out, key)) throw new ProtocolError("ARGS");
  }
  return out;
}

function parseInteger(raw) {
  if (!INT_RE.test(raw)) throw new ProtocolError("VALUE");
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) throw new ProtocolError("VALUE");
  return value;
}

function validId(raw) {
  if (!ID_RE.test(raw)) throw new ProtocolError("VALUE");
  return raw;
}

function validName(raw) {
  if (!NAME_RE.test(raw)) throw new ProtocolError("VALUE");
  return raw;
}

module.exports = { ProtocolError, tokenize, parsePairs, parseInteger, validId, validName };
