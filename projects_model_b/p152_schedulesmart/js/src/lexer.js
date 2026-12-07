"use strict";

const MAX_TOKENS = 24;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: null, args: null, error: "EMPTY" };
  }
  const command = parts[0].toUpperCase();
  if (parts.length - 1 > MAX_TOKENS) {
    return { command: null, args: null, error: "BAD_ARG" };
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 1 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      return { command: null, args: null, error: "BAD_ARG" };
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { command: null, args: null, error: "BAD_ARG" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function parseNonneg(text, low = 0, high = 1e9) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  for (let index = 0; index < text.length; index += 1) {
    if (text[index] < "0" || text[index] > "9") {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isFinite(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function decodeInt(args, key, required = false, fallback = 0, low = 0, high = 1e9) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return required ? null : fallback;
  }
  return parseNonneg(args[key], low, high);
}

function onlyKeys(args, allowed) {
  return Object.keys(args).every((key) => allowed.includes(key));
}

module.exports = { tokenize, parseNonneg, decodeInt, onlyKeys };
