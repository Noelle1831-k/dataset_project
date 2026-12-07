"use strict";

const DIRECTIONS = ["N", "E", "S", "W"];

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((item) => item.length > 0);
  if (parts.length === 0) {
    throw new ProtocolError("SYNTAX");
  }
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) {
    throw new ProtocolError("SYNTAX");
  }
  const fields = {};
  for (const item of parts.slice(1)) {
    const pieces = item.split("=");
    if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    if (!/^[A-Za-z0-9_]+$/.test(key) || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
    fields[key] = pieces[1];
  }
  return { command, fields };
}

function parseInteger(value, low, high) {
  const body = value.startsWith("-") ? value.slice(1) : value;
  if (!/^[0-9]+$/.test(body)) {
    throw new ProtocolError("BAD_ARG");
  }
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new ProtocolError("BAD_ARG");
  }
  return number;
}

function parseCell(value, height, width) {
  const pieces = value.split(",");
  if (pieces.length !== 2) {
    throw new ProtocolError("BAD_ARG");
  }
  return [parseInteger(pieces[0], 0, height - 1), parseInteger(pieces[1], 0, width - 1)];
}

function parseDirection(value) {
  const direction = value.toUpperCase();
  if (!DIRECTIONS.includes(direction)) {
    throw new ProtocolError("BAD_ARG");
  }
  return direction;
}

function requireKeys(fields, required, optional = []) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("BAD_ARG");
    }
  }
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new ProtocolError("SYNTAX");
    }
  }
}

module.exports = {
  DIRECTIONS,
  ProtocolError,
  tokenize,
  parseInteger,
  parseCell,
  parseDirection,
  requireKeys,
};
