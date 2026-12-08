"use strict";

const MAX_POWER = 999;
const MAX_LEVEL = 5;
const MAX_EID = 64;
const MAX_LIMIT = 64;
const MAX_STEPS = 64;
const MAX_HP_FILTER = 10000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function decodePairs(tokens) {
  const args = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq === token.length - 1) {
      return { args: null, error: "BAD_SYNTAX" };
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { args: null, error: "BAD_SYNTAX" };
    }
    args[key] = value;
  }
  return { args, error: null };
}

function parseInteger(raw, low, high) {
  if (raw === undefined || raw === "") {
    return null;
  }
  let body = raw;
  if (body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isWord(raw) {
  return /^[A-Za-z]+$/.test(raw);
}

function splitCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: "", args: {}, error: "EMPTY" };
  }
  const command = tokens[0].toUpperCase();
  if (!isWord(command)) {
    return { command, args: {}, error: "BAD_SYNTAX" };
  }
  if (tokens.length === 1) {
    return { command, args: {}, error: null };
  }
  const decoded = decodePairs(tokens.slice(1));
  if (decoded.error !== null) {
    return { command, args: {}, error: decoded.error };
  }
  return { command, args: decoded.args, error: null };
}

function exactly(args, required, optional = []) {
  const keys = Object.keys(args);
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return false;
    }
  }
  for (const key of keys) {
    if (!required.includes(key) && !optional.includes(key)) {
      return false;
    }
  }
  return true;
}

module.exports = {
  tokenize,
  decodePairs,
  parseInteger,
  isWord,
  splitCommand,
  exactly,
  MAX_POWER,
  MAX_LEVEL,
  MAX_EID,
  MAX_LIMIT,
  MAX_STEPS,
  MAX_HP_FILTER,
};
