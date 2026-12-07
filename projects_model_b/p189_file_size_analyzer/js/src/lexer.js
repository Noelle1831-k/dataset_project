"use strict";

const MAX_ID = 999999;
const MAX_SIZE = 2147483647;
const MAX_K = 100;
const MAX_STEPS = 10000;
const CATEGORY_RE = /^[a-z][a-z0-9_]{0,31}$/;
const COUNTS = { REGISTER: 4, UPDATE: 3, REMOVE: 1, FILTER: 3,
  LEADERBOARD: 1, REPORT: 0, ROLLBACK: 1 };

function errorWith(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function parseUint(token, low, high) {
  if (!/^\d+$/.test(token)) throw errorWith("ARG");
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw errorWith("ARG");
  }
  return value;
}

function parseCategory(token, wildcard) {
  if (wildcard && token === "*") return token;
  if (!CATEGORY_RE.test(token)) throw errorWith("ARG");
  return token;
}

function parsePath(token) {
  if (!token || token.length > 64 || /\s/.test(token)) throw errorWith("ARG");
  return token;
}

function parseLine(line) {
  const trimmed = line.trim();
  if (!trimmed) return null;
  const parts = trimmed.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (parts.length !== 1) throw errorWith("SYNTAX");
    return { cmd: "EXIT", args: [] };
  }
  if (!(cmd in COUNTS) || parts.length - 1 !== COUNTS[cmd]) {
    throw errorWith("SYNTAX");
  }
  let args = [];
  if (cmd === "REGISTER") {
    args = [parseUint(parts[1], 1, MAX_ID), parsePath(parts[2]),
      parseUint(parts[3], 0, MAX_SIZE), parseCategory(parts[4], false)];
  } else if (cmd === "UPDATE") {
    args = [parseUint(parts[1], 1, MAX_ID), parseUint(parts[2], 0, MAX_SIZE),
      parseCategory(parts[3], false)];
  } else if (cmd === "REMOVE") {
    args = [parseUint(parts[1], 1, MAX_ID)];
  } else if (cmd === "FILTER") {
    const low = parseUint(parts[2], 0, MAX_SIZE);
    const high = parseUint(parts[3], 0, MAX_SIZE);
    if (low > high) throw errorWith("ARG");
    args = [parseCategory(parts[1], true), low, high];
  } else if (cmd === "LEADERBOARD") {
    args = [parseUint(parts[1], 1, MAX_K)];
  } else if (cmd === "ROLLBACK") {
    args = [parseUint(parts[1], 0, MAX_STEPS)];
  }
  return { cmd, args };
}

module.exports = { parseLine, MAX_ID, MAX_SIZE, MAX_K, MAX_STEPS };
