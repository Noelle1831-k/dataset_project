"use strict";

const MIN_STAT = 0;
const MAX_STAT = 10000;
const MAX_ID_LEN = 24;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isIdentifier(value) {
  if (value.length === 0 || value.length > MAX_ID_LEN) {
    return false;
  }
  for (const character of value) {
    const code = character.charCodeAt(0);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || character === "-" || character === "_")) {
      return false;
    }
  }
  return true;
}

function requireId(value) {
  if (!isIdentifier(value)) {
    throw new LexError("ERR ARG");
  }
  return value;
}

function decodeInt(raw, low = MIN_STAT, high = MAX_STAT) {
  if (!/^-?[0-9]+$/.test(raw)) {
    throw new LexError("ERR ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ERR BOUNDS");
  }
  return value;
}

function decodeList(raw, lowCount, highCount) {
  const parts = raw.split(",");
  if (parts.some((part) => !isIdentifier(part))) {
    throw new LexError("ERR ARG");
  }
  if (parts.length < lowCount || parts.length > highCount) {
    throw new LexError("ERR PARTY_SIZE");
  }
  if (new Set(parts).size !== parts.length) {
    throw new LexError("ERR MEMBER_DUP");
  }
  return parts;
}

function parseLine(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 0 || tokens[0] === "") {
    return null;
  }
  const command = tokens[0].toUpperCase();
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    if (token.split("=").length !== 2) {
      throw new LexError("ERR SYNTAX");
    }
    const [key, value] = token.split("=");
    if (key === "" || value === "" || Object.hasOwn(args, key)) {
      throw new LexError("ERR SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

module.exports = { LexError, requireId, decodeInt, decodeList, parseLine };
