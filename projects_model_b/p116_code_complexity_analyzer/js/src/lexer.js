"use strict";

const COMMANDS = new Set([
  "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
  "INSPECT", "LEADERBOARD", "REPORT",
]);

function isIdentifier(text) {
  if (!text || text.length > 32) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function parseLine(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 1 && tokens[0] === "") {
    return { command: "", fields: {}, error: null };
  }
  const raw = tokens[0];
  const command = raw === "QUIT" ? "EXIT" : raw;
  if (command === "EXIT") {
    return { command, fields: {}, error: tokens.length === 1 ? null : "ARG" };
  }
  if (!COMMANDS.has(command)) {
    return { command: "", fields: {}, error: "UNKNOWN" };
  }
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.split("=");
    if (split.length !== 2 || split[0] === "" || split[1] === "") {
      return { command: "", fields: {}, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, split[0])) {
      return { command: "", fields: {}, error: "SYNTAX" };
    }
    fields[split[0]] = split[1];
  }
  return { command, fields, error: null };
}

function parseIntStrict(text, low, high) {
  if (!/^[0-9]+$/.test(text || "") || (text.length > 1 && text[0] === "0")) {
    return { value: null, error: "ARG" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

function rejectExtra(fields, allowed) {
  const accepted = new Set(allowed);
  for (const key of Object.keys(fields)) {
    if (!accepted.has(key)) {
      return "ARG";
    }
  }
  return null;
}

module.exports = { COMMANDS, isIdentifier, parseLine, parseIntStrict, rejectExtra };
