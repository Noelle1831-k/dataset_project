"use strict";
const ARITY = {
  DEFINE: [5, 5], UPDATE: [3, 3], REMOVE: [1, 1], ROLLBACK: [0, 1],
  FILTER: [1, 2], LEADERBOARD: [1, 1], REPORT: [0, 0],
  INSPECT: [1, 1], EXIT: [0, 0], QUIT: [0, 0],
};

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntStrict(token) {
  if (typeof token !== "string" || !/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function decode(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { name: "", args: [] };
  }
  const name = tokens[0];
  const args = tokens.slice(1);
  const rule = ARITY[name];
  if (rule !== undefined && (args.length < rule[0] || args.length > rule[1])) {
    return null;
  }
  return { name, args };
}

module.exports = { decode, parseIntStrict, tokenize };
