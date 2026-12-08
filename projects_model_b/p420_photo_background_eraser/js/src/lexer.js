"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const MAX_ID = 32;

function decodeId(raw) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > MAX_ID) {
    throw new LexError("BAD_ARG");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(raw)) {
    throw new LexError("BAD_ARG");
  }
  return raw;
}

function decodeInt(raw, low = 0, high = null) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw)) {
    throw new LexError("BAD_ARG");
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || (high !== null && value > high)) {
    throw new LexError("BAD_ARG");
  }
  return value;
}

function decodeColor(raw) {
  const body = raw.startsWith("#") ? raw.slice(1) : raw;
  if (!/^[0-9A-Fa-f]{6}$/.test(body)) {
    throw new LexError("BAD_ARG");
  }
  return parseInt(body, 16);
}

function colorText(value) {
  return "#" + value.toString(16).toUpperCase().padStart(6, "0");
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts[0] === "") {
    return { command: null, args: {} };
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 1 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      throw new LexError("BAD_SYNTAX");
    }
    const key = token.slice(0, equals).toLowerCase();
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("BAD_SYNTAX");
    }
    args[key] = token.slice(equals + 1);
  }
  return { command: parts[0].toUpperCase(), args };
}

function requireArgs(args, keys) {
  const actual = Object.keys(args);
  if (actual.length !== keys.length || keys.some((key) => !(key in args))) {
    throw new LexError("BAD_ARG");
  }
  return keys.map((key) => args[key]);
}

module.exports = {
  LexError,
  decodeId,
  decodeInt,
  decodeColor,
  colorText,
  parseLine,
  requireArgs,
};
