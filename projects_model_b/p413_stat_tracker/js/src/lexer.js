"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,24}$/;
const INT_RE = /^[0-9]+$/;

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: "", args: {} };
  }
  const command = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals === token.length - 1) {
      throw new ParseError("BAD_ARG");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (key !== key.toLowerCase() || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ParseError("BAD_ARG");
    }
    args[key] = value;
  }
  return { command, args };
}

function parseUint(raw, limit = 1000000) {
  if (!INT_RE.test(raw)) {
    throw new ParseError("BAD_ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value > limit) {
    throw new ParseError("BAD_ARG");
  }
  return value;
}

function validateId(raw) {
  if (typeof raw !== "string" || !ID_RE.test(raw)) {
    throw new ParseError("BAD_ARG");
  }
  return raw;
}

function validateName(raw) {
  if (typeof raw !== "string" || !NAME_RE.test(raw)) {
    throw new ParseError("BAD_ARG");
  }
  return raw;
}

function validateSport(raw) {
  if (typeof raw !== "string" || !isValidSport(raw)) {
    throw new ParseError("BAD_ARG");
  }
  return raw;
}

function validateRole(raw) {
  if (typeof raw !== "string" || !isValidRole(raw)) {
    throw new ParseError("BAD_ARG");
  }
  return raw;
}

function checkKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new ParseError("BAD_ARG");
    }
  }
}

const { isValidSport, isValidRole } = require("./domain");
module.exports = {
  ParseError, tokenize, parseUint, validateId, validateName,
  validateSport, validateRole, checkKeys,
};
