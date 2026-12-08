"use strict";

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function has(obj, key) {
  return Object.prototype.hasOwnProperty.call(obj, key);
}

function decodeInt(token) {
  if (token === undefined || token === null || token === "") {
    throw new LexError("ARG");
  }
  const body = token[0] === "-" ? token.slice(1) : token;
  if (body === "" || !/^[0-9]+$/.test(body)) {
    throw new LexError("ARG");
  }
  return parseInt(token, 10);
}

function decodeWord(token, limit = 24) {
  if (token === undefined || token.length === 0 || token.length > limit) {
    throw new LexError("ARG");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(token)) {
    throw new LexError("ARG");
  }
  return token;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: "", args: {} };
  }
  const command = parts[0].toUpperCase();
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    const pieces = part.split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      throw new LexError("SYNTAX");
    }
    const rawKey = pieces[0];
    const key = rawKey.toLowerCase();
    if (!/^[a-z0-9_]+$/.test(rawKey) || has(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = pieces[1];
  }
  return { command, args };
}

function checkKeys(args, allowed, required = []) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!has(args, key)) {
      throw new LexError("ARG");
    }
  }
}

function boundedInt(args, key, low, high, fallback) {
  if (!has(args, key)) {
    if (fallback === undefined) {
      throw new LexError("ARG");
    }
    return fallback;
  }
  const value = decodeInt(args[key]);
  if (value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function metricName(args, key = "metric") {
  const value = has(args, key) ? args[key].toLowerCase() : "";
  if (!["speed", "agility", "accuracy"].includes(value)) {
    throw new LexError("ARG");
  }
  return value;
}

module.exports = {
  LexError,
  has,
  decodeInt,
  decodeWord,
  tokenize,
  checkKeys,
  boundedInt,
  metricName,
};
