"use strict";
class ProtocolError extends Error {
  constructor(code) { super(code); this.code = code; }
}
function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || !parts[0]) throw new ProtocolError("ERR SYNTAX");
  const command = parts[0].toUpperCase();
  const pairs = {};
  for (const part of parts.slice(1)) {
    if (part.split("=").length !== 2) throw new ProtocolError("ERR SYNTAX");
    const [key, value] = part.split("=");
    if (!key || !value || !/^[A-Za-z0-9_]+$/.test(key) || pairs[key] !== undefined) {
      throw new ProtocolError("ERR SYNTAX");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}
function decodeInt(text) {
  if (typeof text !== "string" || !/^\d+$/.test(text) || text.length > 12) {
    throw new ProtocolError("ERR RANGE");
  }
  return parseInt(text, 10);
}
function rangeInt(text, low, high) {
  const value = decodeInt(text);
  if (value < low || value > high) throw new ProtocolError("ERR RANGE");
  return value;
}
function requireKeys(pairs, required, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ProtocolError("ERR FIELD");
  }
  for (const key of required) {
    if (pairs[key] === undefined) throw new ProtocolError("ERR SYNTAX");
  }
}
function decodeUser(text) {
  if (!/^[A-Za-z0-9_]{1,16}$/.test(text)) throw new ProtocolError("ERR RANGE");
  return text;
}
module.exports = { ProtocolError, tokenize, decodeInt, rangeInt, requireKeys, decodeUser };
