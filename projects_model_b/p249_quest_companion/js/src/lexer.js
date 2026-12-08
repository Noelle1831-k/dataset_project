"use strict";

// Lexical boundary: tokenize one line and canonicalize its key/value fields.

const MAX_ID = 24;
const MAX_NAME = 32;
const MAX_TAGS = 4;
const MAX_TAG = 12;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isAsciiAlnum(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
}

function validToken(text, limit, allowDot = false) {
  if (!text || text.length > limit) {
    return false;
  }
  for (const ch of text) {
    if (isAsciiAlnum(ch) || ch === "_" || ch === "-") {
      continue;
    }
    if (allowDot && ch === ".") {
      continue;
    }
    return false;
  }
  return true;
}

function decodeNonNegative(raw) {
  if (!raw || raw.length > 9 || !/^[0-9]+$/.test(raw)) {
    throw new LexError("TYPE");
  }
  return parseInt(raw, 10);
}

function splitTags(raw) {
  const parts = raw.split(",");
  if (parts.length > MAX_TAGS) {
    throw new LexError("TAG");
  }
  const seen = [];
  for (const part of parts) {
    if (!validToken(part, MAX_TAG)) {
      throw new LexError("TAG");
    }
    const tag = part.toLowerCase();
    if (seen.includes(tag)) {
      throw new LexError("TAG");
    }
    seen.push(tag);
  }
  return seen;
}

function lexLine(line) {
  const stripped = line.trim();
  if (!stripped) {
    return null;
  }
  const tokens = stripped.split(/\s+/);
  const command = tokens[0].toUpperCase();
  if (!/^[A-Z]{1,16}$/.test(command)) {
    throw new LexError("CMD");
  }
  const fields = Object.create(null);
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const eq = token.indexOf("=");
    if (eq < 0 || eq !== token.lastIndexOf("=")) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, eq).toLowerCase();
    const value = token.slice(eq + 1);
    if (!key || !value || !/^[a-z][a-z0-9_]{0,23}$/.test(key)) {
      throw new LexError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("ARG");
    }
    fields[key] = value;
  }
  return { command, fields };
}

module.exports = {
  MAX_ID,
  MAX_NAME,
  LexError,
  decodeNonNegative,
  splitTags,
  validToken,
  isAsciiAlnum,
  lexLine,
};
