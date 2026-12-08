"use strict";

const { CommandError } = require("./domain.js");

const KEY_PATTERN = /^[a-z][a-z0-9_]{0,15}$/;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;

function splitCommand(line) {
  const parts = line.trim().split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z][A-Z0-9_]{0,15}$/.test(command)) {
    throw new CommandError("SYNTAX");
  }
  const options = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 1 || equals === token.length - 1 || token.indexOf("=", equals + 1) !== -1) {
      throw new CommandError("SYNTAX");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!KEY_PATTERN.test(key)) throw new CommandError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(options, key)) throw new CommandError("ARG");
    options[key] = value;
  }
  return { command, options };
}

function parseIntStrict(raw, low, high) {
  if (!/^[+-]?\d+$/.test(raw)) throw new CommandError("ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

function parseFlag(raw) {
  return parseIntStrict(raw, 0, 1) === 1;
}

function identifier(raw) {
  if (!ID_PATTERN.test(raw)) throw new CommandError("ARG");
  return raw;
}

function requireExact(options, keys) {
  const actual = Object.keys(options);
  if (actual.length !== keys.length) throw new CommandError("ARG");
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(options, key)) throw new CommandError("ARG");
  }
}

module.exports = { CommandError, splitCommand, parseIntStrict, parseFlag, identifier, requireExact };
