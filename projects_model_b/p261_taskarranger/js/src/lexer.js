"use strict";

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decimalOk(text) {
  if (!text || text.length > 24) {
    return false;
  }
  return /^-?\d+$/.test(text);
}

function parseIntStrict(text, low, high) {
  if (!decimalOk(text)) {
    throw new CliError("BAD_ARG");
  }
  const value = Number(text);
  if (value < low || value > high) {
    throw new CliError("BAD_ARG");
  }
  return value;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0];
  if (!/^[A-Z]+$/.test(command)) {
    throw new CliError("SYNTAX");
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const at = part.indexOf("=");
    if (at < 0) {
      throw new CliError("SYNTAX");
    }
    const key = part.slice(0, at);
    const value = part.slice(at + 1);
    if (!key || !value || !/^[A-Za-z0-9_]+$/.test(key)) {
      throw new CliError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new CliError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function permit(fields, names) {
  for (const key of Object.keys(fields)) {
    if (!names.includes(key)) {
      throw new CliError("BAD_ARG");
    }
  }
}

function need(fields, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) {
      throw new CliError("BAD_ARG");
    }
  }
}

function exact(fields, names) {
  need(fields, names);
  permit(fields, names);
}

module.exports = { CliError, parseIntStrict, tokenize, permit, need, exact };
