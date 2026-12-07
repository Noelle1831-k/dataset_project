"use strict";

const MAX_TOKENS = 16;
const MAX_ID = 32;
const MAX_LABEL = 48;

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isIdentifier(value, limit = MAX_ID) {
  if (typeof value !== "string" || value.length < 1 || value.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(value);
}

function isLabel(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > MAX_LABEL) {
    return false;
  }
  return /^[A-Za-z0-9_.:-]+$/.test(value);
}

function parseLine(line) {
  const text = line.trim();
  if (text === "") {
    return null;
  }
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    throw new CliError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    throw new CliError("SYNTAX");
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 0 || equals !== token.lastIndexOf("=")) {
      throw new CliError("SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (key === "" || value === "" || !/^[a-z_]+$/.test(key)) {
      throw new CliError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CliError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireArgs(args, allowed, required = []) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new CliError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new CliError("SYNTAX");
    }
  }
}

function readInt(args, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (fallback === undefined) {
      throw new CliError("SYNTAX");
    }
    return fallback;
  }
  const text = args[key];
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length || !/^[0-9]+$/.test(text.slice(start))) {
    throw new CliError("BAD_ARG");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || (low !== undefined && value < low) ||
      (high !== undefined && value > high)) {
    throw new CliError("BAD_ARG");
  }
  return value;
}

function readEnum(args, key, choices, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (fallback === undefined) {
      throw new CliError("SYNTAX");
    }
    return fallback;
  }
  const value = args[key].toLowerCase();
  if (!choices.includes(value)) {
    throw new CliError("BAD_ARG");
  }
  return value;
}

function readId(args, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) {
      throw new CliError("SYNTAX");
    }
    return undefined;
  }
  if (!isIdentifier(args[key])) {
    throw new CliError("BAD_ARG");
  }
  return args[key];
}

function readLabel(args, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) {
      throw new CliError("SYNTAX");
    }
    return undefined;
  }
  if (!isLabel(args[key])) {
    throw new CliError("BAD_ARG");
  }
  return args[key];
}

module.exports = {
  MAX_TOKENS, MAX_ID, MAX_LABEL, CliError, isIdentifier, isLabel,
  parseLine, requireArgs, readInt, readEnum, readId, readLabel
};
