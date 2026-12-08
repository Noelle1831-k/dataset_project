"use strict";

const COMMANDS = {
  LOAD: ["id", "bpm", "gain", "beats"],
  UPDATE: ["id", "bpm", "gain"],
  REMOVE: ["id"],
  BLEND: ["out", "a", "b", "fade", "shift"],
  ROLLBACK: ["steps"],
  INSPECT: ["id"],
  LEADERBOARD: ["metric", "n"],
};

function parseLine(raw) {
  const tokens = raw.trim() === "" ? [] : raw.trim().split(/\s+/);
  if (tokens.length === 0) return { command: null, args: {}, error: null };
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return tokens.length === 1
      ? { command: "STOP", args: {}, error: null }
      : { command: null, args: {}, error: "SYNTAX" };
  }
  if (!Object.prototype.hasOwnProperty.call(COMMANDS, command)) {
    return { command: null, args: {}, error: "SYNTAX" };
  }
  const args = {};
  for (const token of tokens.slice(1)) {
    if (token.split("=").length !== 2) return { command: null, args: {}, error: "SYNTAX" };
    const [key, value] = token.split("=");
    if (!key || !value || Object.prototype.hasOwnProperty.call(args, key)) {
      return { command: null, args: {}, error: "SYNTAX" };
    }
    args[key] = value;
  }
  const required = COMMANDS[command];
  if (Object.keys(args).length !== required.length) {
    return { command: null, args: {}, error: "SYNTAX" };
  }
  return { command, args, error: null };
}

function validId(value) {
  return typeof value === "string" && /^[A-Za-z0-9_-]{1,16}$/.test(value);
}

function parseIntStrict(value) {
  if (typeof value !== "string" || !/^[+-]?[0-9]+$/.test(value)) return undefined;
  const number = Number(value);
  return Number.isSafeInteger(number) ? number : undefined;
}

function intArg(args, key, low, high) {
  const parsed = parseIntStrict(args[key]);
  if (parsed === undefined || parsed < low || parsed > high) return undefined;
  return parsed;
}

module.exports = { parseLine, validId, parseIntStrict, intArg };
