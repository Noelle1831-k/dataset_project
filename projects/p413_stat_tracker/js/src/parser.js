"use strict";

const MAX_ID = 1000000;
const MAX_METRIC = 1000000;
const MAX_NAME = 32;
const METRICS = ["goals", "assists", "saves", "points"];
const COMMANDS = ["INIT", "ADD", "UPDATE", "DEL", "UNDO", "QUERY", "RANK", "STATS", "QUIT"];

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parse_int(token, low, high) {
  if (token === undefined || token === null || token.length === 0) {
    throw new InputError("ERR ARG");
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    throw new InputError("ERR ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("ERR ARG");
  }
  return value;
}

function valid_name(token) {
  if (token === undefined || token.length === 0 || token.length > MAX_NAME) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function parse_metric(token) {
  if (token === undefined || !METRICS.includes(token.toLowerCase())) {
    throw new InputError("ERR METRIC");
  }
  return token.toLowerCase();
}

function parse_line(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return null;
  }
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!COMMANDS.includes(command)) {
    throw new InputError("ERR SYNTAX");
  }
  return { command, args: parts.slice(1) };
}

module.exports = {
  MAX_ID, MAX_METRIC, MAX_NAME, METRICS, COMMANDS,
  InputError, parse_int, valid_name, parse_metric, parse_line
};
