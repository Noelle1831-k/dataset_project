"use strict";

const ARITY = {
  CREATE: 1,
  ADD: 3,
  UPDATE: 3,
  REMOVE: 2,
  FILTER: 3,
  PALETTE: 2,
  ROLLBACK: 2,
  EXIT: 0,
  QUIT: 0,
};

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeProject(token) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(token)) {
    return null;
  }
  return token;
}

function decodeHex(token) {
  if (!/^[0-9A-Fa-f]{6}$/.test(token)) {
    return null;
  }
  return token.toUpperCase();
}

function decodeUint(token, low, high) {
  if (!/^[0-9]{1,9}$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function decodeBucket(token) {
  if (token === "*") {
    return -1;
  }
  return decodeUint(token, 0, 15);
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, args: [], error: "EMPTY" };
  }
  const command = tokens[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(ARITY, command)) {
    return { command: null, args: [], error: "UNKNOWN" };
  }
  if (tokens.length - 1 !== ARITY[command]) {
    return { command: null, args: [], error: "SYNTAX" };
  }
  return { command, args: tokens.slice(1), error: null };
}

module.exports = {
  ARITY,
  tokenize,
  decodeProject,
  decodeHex,
  decodeUint,
  decodeBucket,
  parseCommand,
};
