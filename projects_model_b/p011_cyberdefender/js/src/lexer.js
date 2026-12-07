"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  const tokens = text.split(/\s+/);
  if (tokens.length > 64) {
    throw new ProtocolError("SYNTAX");
  }
  return tokens;
}

function isDigits(token) {
  if (token.length === 0) {
    return false;
  }
  for (const ch of token) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseUint(token, low, high) {
  if (!isDigits(token)) {
    throw new ProtocolError("ARG");
  }
  const value = parseInt(token, 10);
  if (Number.isNaN(value) || value < low || value > high) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function parseId(token) {
  if (token.length < 1 || token.length > 15) {
    throw new ProtocolError("ARG");
  }
  for (const ch of token) {
    const ok = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z") ||
      (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      throw new ProtocolError("ARG");
    }
  }
  return token;
}

function parseSource(token) {
  if (token.length < 1 || token.length > 31) {
    throw new ProtocolError("ARG");
  }
  for (const ch of token) {
    const ok = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z") ||
      (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      throw new ProtocolError("ARG");
    }
  }
  return token;
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0] === "" || parts[1] === "") {
      throw new ProtocolError("SYNTAX");
    }
    const key = parts[0];
    if (!allowed.includes(key)) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("DUPLICATE");
    }
    pairs[key] = parts[1];
  }
  return pairs;
}

function requireFields(pairs, names) {
  for (const name of names) {
    if (pairs[name] === undefined) {
      throw new ProtocolError("ARG");
    }
  }
}

module.exports = {
  ProtocolError,
  tokenize,
  parseUint,
  parseId,
  parseSource,
  parsePairs,
  requireFields
};
