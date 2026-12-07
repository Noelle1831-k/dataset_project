"use strict";

class InputError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
    this.detail = detail || "";
  }
}

function requireArgc(tokens, expected, usage) {
  if (tokens.length !== expected) {
    throw new InputError("SYNTAX", usage);
  }
}

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function decodeInt(token, label, low, high) {
  if (token === undefined || token === "" || !/^[+-]?[0-9]+$/.test(token)) {
    throw new InputError("SYNTAX", label);
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value)) {
    throw new InputError("SYNTAX", label);
  }
  if (low !== undefined && value < low) {
    throw new InputError("DOMAIN", label);
  }
  if (high !== undefined && value > high) {
    throw new InputError("DOMAIN", label);
  }
  return value;
}

function decodeUid(token) {
  if (token === undefined || token.length < 1 || token.length > 12) {
    throw new InputError("SYNTAX", "uid");
  }
  for (let index = 0; index < token.length; index += 1) {
    const char = token[index];
    const code = token.charCodeAt(index);
    const alnum = (code >= 48 && code <= 57) || (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    if (!alnum && char !== "_" && char !== "-") {
      throw new InputError("SYNTAX", "uid");
    }
  }
  return token;
}

function decodeChoice(token, allowed, label) {
  if (token === undefined) {
    throw new InputError("SYNTAX", label);
  }
  const normalized = token.toUpperCase();
  if (!allowed.includes(normalized)) {
    throw new InputError("DOMAIN", label);
  }
  return normalized;
}

module.exports = { InputError, requireArgc, tokenize, decodeInt, decodeUid, decodeChoice };
