"use strict";

const KEY_MAX = 32;
const VALUE_MAX = 160;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeInt(text, minimum, maximum) {
  if (typeof text !== "string" || !/^[0-9]+$/.test(text)) {
    throw new CliError("BAD_ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new CliError("BAD_ARG");
  }
  if (minimum !== undefined && value < minimum) throw new CliError("BAD_ARG");
  if (maximum !== undefined && value > maximum) throw new CliError("BAD_ARG");
  return value;
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) throw new CliError("EMPTY");
  const command = tokens[0];
  if (command.includes("=") || command.length > KEY_MAX) throw new CliError("SYNTAX");
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split < 0) throw new CliError("SYNTAX");
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (key.length === 0 || key.length > KEY_MAX || value.length > VALUE_MAX) {
      throw new CliError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new CliError("BAD_ARG");
  }
}

function requireFields(fields, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("BAD_ARG");
  }
}

function getInt(fields, key, minimum, maximum, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) throw new CliError("BAD_ARG");
    return fallback;
  }
  return decodeInt(fields[key], minimum, maximum);
}

module.exports = { CliError, parseLine, decodeInt, rejectUnknown, requireFields, getInt };
