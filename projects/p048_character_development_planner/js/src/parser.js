"use strict";

function parse_int(token, low, high) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parse_name(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (!/^[A-Za-z0-9_-]{1,31}$/.test(token)) {
    return null;
  }
  return token;
}

function split_command(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parse_command(line) {
  return split_command(line);
}

module.exports = { parse_int, parse_name, split_command, parse_command };
