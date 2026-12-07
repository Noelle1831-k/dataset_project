"use strict";

const INT_MIN = -2000000000;
const INT_MAX = 2000000000;

function decodeInteger(raw) {
  if (typeof raw !== "string" || raw.length === 0) {
    return null;
  }
  const hasSign = raw[0] === "+" || raw[0] === "-";
  const body = hasSign ? raw.slice(1) : raw;
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  if (!/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < INT_MIN || value > INT_MAX) {
    return null;
  }
  return value === 0 ? 0 : value;
}

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { kind: "blank" };
  }
  const parts = text.split(/\s+/);
  const command = parts[0];
  if (command === "EXIT" || command === "QUIT") {
    if (parts.length === 1) {
      return { kind: "command", command, args: {} };
    }
    return { kind: "error", code: "SYNTAX" };
  }
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const separator = item.indexOf("=");
    if (separator <= 0 || separator !== item.lastIndexOf("=")) {
      return { kind: "error", code: "SYNTAX" };
    }
    const key = item.slice(0, separator);
    const value = item.slice(separator + 1);
    if (value.length === 0 || Object.prototype.hasOwnProperty.call(args, key)) {
      return { kind: "error", code: "SYNTAX" };
    }
    args[key] = value;
  }
  return { kind: "command", command, args };
}

function requireKeys(args, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return "SYNTAX";
    }
  }
  return null;
}

function positive(args, key, maximum = INT_MAX) {
  const value = decodeInteger(args[key]);
  if (value === null || value <= 0 || value > maximum) {
    return null;
  }
  return value;
}

function nonnegative(args, key, maximum = INT_MAX) {
  const value = decodeInteger(args[key]);
  if (value === null || value < 0 || value > maximum) {
    return null;
  }
  return value;
}

module.exports = {
  decodeInteger,
  parseLine,
  requireKeys,
  positive,
  nonnegative,
};
