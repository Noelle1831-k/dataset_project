"use strict";

const MIN_INT = -1000000000;
const MAX_INT = 1000000000;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const params = Object.create(null);
  for (const raw of parts.slice(1)) {
    if ((raw.match(/=/g) || []).length !== 1) throw new CommandError("BAD_ARG");
    const split = raw.split("=");
    const key = split[0].trim().toLowerCase();
    const value = split[1];
    if (!key || !value || Object.prototype.hasOwnProperty.call(params, key)) {
      throw new CommandError("BAD_ARG");
    }
    params[key] = value;
  }
  return { command, params };
}

function decodeInt(text, name, minimum = MIN_INT, maximum = MAX_INT) {
  if (!/^[+-]?[0-9]+$/.test(text)) throw new CommandError("BAD_ARG");
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < minimum || value > maximum) {
    throw new CommandError(name === "index" && value > maximum ? "NOT_FOUND" : "BAD_ARG");
  }
  return value;
}

function decodeValue(text) {
  if (text.toUpperCase() === "NA") return null;
  return decodeInt(text, "value");
}

function requireKeys(params, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) throw new CommandError("BAD_ARG");
  }
}

function rejectUnknown(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new CommandError("BAD_ARG");
  }
}

function decodeId(text) {
  if (!text || text.length > 48 || !/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new CommandError("BAD_ARG");
  }
  return text;
}

function decodeLabel(text) {
  if (!text || text.length > 64 || /\s/.test(text) || text.includes("=")) {
    throw new CommandError("BAD_ARG");
  }
  return text;
}

module.exports = {
  CommandError,
  tokenize,
  decodeInt,
  decodeValue,
  requireKeys,
  rejectUnknown,
  decodeId,
  decodeLabel,
};
