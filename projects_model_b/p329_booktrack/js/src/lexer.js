"use strict";

const MAX_TOKENS = 10;
const MAX_KEY = 15;
const MAX_VALUE = 79;

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) throw protocolError("SYNTAX");
  const command = parts[0];
  if (command.length > MAX_KEY || !/^[A-Za-z]+$/.test(command)) {
    throw protocolError("SYNTAX");
  }
  const args = Object.create(null);
  for (const item of parts.slice(1)) {
    const split = item.indexOf("=");
    if (split <= 0) throw protocolError("SYNTAX");
    const key = item.slice(0, split);
    const value = item.slice(split + 1);
    if (key.length > MAX_KEY || !/^[A-Za-z]+$/.test(key)) {
      throw protocolError("SYNTAX");
    }
    if (!value || value.length > MAX_VALUE || !/^[A-Za-z0-9_.:-]+$/.test(value)) {
      throw protocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw protocolError("SYNTAX");
    }
    args[key] = value;
  }
  return { command: command.toUpperCase(), args };
}

function requireArg(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw protocolError("ARG");
  }
  return args[key];
}

function parseBoundInt(text, low, high) {
  if (typeof text !== "string" || !/^-?[0-9]+$/.test(text)) {
    throw protocolError("RANGE");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw protocolError("RANGE");
  }
  return value;
}

function parseChoice(text, choices, code = "ARG") {
  if (!choices.includes(text)) throw protocolError(code);
  return text;
}

module.exports = {
  protocolError,
  parseLine,
  requireArg,
  parseBoundInt,
  parseChoice,
};
