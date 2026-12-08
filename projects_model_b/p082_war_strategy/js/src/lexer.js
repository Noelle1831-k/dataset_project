"use strict";

const BAD_SYNTAX = "BAD_SYNTAX";
const BAD_TYPE = "BAD_TYPE";
const BAD_RANGE = "BAD_RANGE";
const BAD_ARG = "BAD_ARG";

class ProtocolError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
    this.detail = detail || "";
  }
}

function parseLine(line) {
  const trimmed = line.trim();
  if (!trimmed) return null;
  const parts = trimmed.split(/\s+/);
  const command = parts[0];
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const marker = part.indexOf("=");
    if (marker <= 0 || marker !== part.lastIndexOf("=") || marker === part.length - 1) {
      throw new ProtocolError(BAD_SYNTAX, part);
    }
    const key = part.slice(0, marker);
    const value = part.slice(marker + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError(BAD_ARG, "duplicate " + key);
    }
    args[key] = value;
  }
  return { command, args };
}

function decodeInt(value, low, high) {
  if (typeof value !== "string" || value.length === 0) {
    throw new ProtocolError(BAD_TYPE, "integer");
  }
  const body = value.startsWith("-") ? value.slice(1) : value;
  if (!body || !/^[0-9]+$/.test(body)) {
    throw new ProtocolError(BAD_TYPE, value);
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number)) {
    throw new ProtocolError(BAD_TYPE, value);
  }
  if (number < low || number > high) {
    throw new ProtocolError(BAD_RANGE, value);
  }
  return number;
}

function optionalInt(args, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) return fallback;
  return decodeInt(args[key], low, high);
}

function requiredInt(args, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw new ProtocolError(BAD_ARG, "missing " + key);
  }
  return decodeInt(args[key], low, high);
}

function textArg(args, key, limit = 16) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw new ProtocolError(BAD_ARG, "missing " + key);
  }
  const value = args[key];
  if (value.length < 1 || value.length > limit || !/^[A-Za-z0-9_]+$/.test(value)) {
    throw new ProtocolError(BAD_ARG, key);
  }
  return value;
}

function allowOnly(args, allowed) {
  for (const key of Object.keys(args)) {
    if (allowed.indexOf(key) < 0) {
      throw new ProtocolError(BAD_ARG, "unknown " + key);
    }
  }
}

function floorDiv(left, right) {
  return Math.floor(left / right);
}

module.exports = {
  BAD_SYNTAX,
  BAD_TYPE,
  BAD_RANGE,
  BAD_ARG,
  ProtocolError,
  parseLine,
  decodeInt,
  optionalInt,
  requiredInt,
  textArg,
  allowOnly,
  floorDiv,
};
