"use strict";

const INT_RE = /^-?[0-9]+$/;
const KEY_RE = /^[A-Za-z][A-Za-z0-9_]*$/;
const ID_RE = /^[A-Za-z0-9_]{1,10}$/;
const INT_LIMIT = 1000000000;

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function parseInteger(value, low, high, code = "BAD_ARG") {
  if (typeof value !== "string" || !INT_RE.test(value)) {
    throw protocolError(code);
  }
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw protocolError(code);
  }
  return number;
}

function parseId(value) {
  if (typeof value !== "string" || !ID_RE.test(value)) {
    throw protocolError("BAD_ARG");
  }
  return value;
}

function parseLine(line) {
  const text = line.trim();
  if (text === "" || text.startsWith("#")) {
    return null;
  }
  const tokens = text.split(/\s+/);
  const command = tokens[0];
  if (!/^[A-Z]+$/.test(command)) {
    throw protocolError("UNKNOWN_CMD");
  }
  if (tokens.length > 9) {
    throw protocolError("BAD_ARG");
  }
  const args = Object.create(null);
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      throw protocolError("BAD_ARG");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!KEY_RE.test(key) || value.length === 0 || key in args) {
      throw protocolError("BAD_ARG");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireKeys(args, required, optional = []) {
  for (const key of required) {
    if (!(key in args)) {
      throw protocolError("BAD_ARG");
    }
  }
  for (const key of Object.keys(args)) {
    if (!required.includes(key) && !optional.includes(key)) {
      throw protocolError("BAD_ARG");
    }
  }
}

function literal(value, choices, code = "BAD_ARG") {
  if (!choices.includes(value)) {
    throw protocolError(code);
  }
  return value;
}

module.exports = {
  INT_LIMIT,
  protocolError,
  parseInteger,
  parseId,
  parseLine,
  requireKeys,
  literal,
};
