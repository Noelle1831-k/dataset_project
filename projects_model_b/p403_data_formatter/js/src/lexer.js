"use strict";

const INT_LIMIT = 1000000000;
const ID_RE = /^[A-Za-z0-9_-]{1,32}$/;
const COL_RE = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const CMD_RE = /^[A-Za-z]+$/;
const INT_RE = /^-?\d+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function requireKeys(params, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(params)) {
    if (!allowed.has(key)) throw new ProtocolError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

function decodeInt(text) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    throw new ProtocolError("ARG");
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < -INT_LIMIT || value > INT_LIMIT) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function decodeList(text, limit = 8) {
  if (typeof text !== "string") throw new ProtocolError("ARG");
  const parts = text.split(",");
  if (parts.length === 0 || parts.length > limit || parts.some((part) => part.length === 0)) {
    throw new ProtocolError("ARG");
  }
  return parts;
}

function decodeRow(text, width) {
  const parts = decodeList(text, 8);
  if (width <= 0 || parts.length !== width) throw new ProtocolError("ARG");
  return parts.map(decodeInt);
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) return null;
  const words = trimmed.split(/\s+/);
  const command = words[0];
  if (!CMD_RE.test(command)) throw new ProtocolError("SYNTAX");
  const params = {};
  for (const item of words.slice(1)) {
    if (item.split("=").length !== 2) throw new ProtocolError("SYNTAX");
    const at = item.indexOf("=");
    const key = item.slice(0, at);
    const value = item.slice(at + 1);
    if (key.length === 0 || value.length === 0) throw new ProtocolError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ProtocolError("SYNTAX");
    }
    params[key] = value;
  }
  return { command: command.toUpperCase(), params };
}

module.exports = { ProtocolError, requireKeys, decodeInt, decodeList, decodeRow, tokenize, ID_RE, COL_RE };
