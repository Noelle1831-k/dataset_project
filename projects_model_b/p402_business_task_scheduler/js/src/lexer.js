"use strict";

const COMMANDS = ["REGISTER", "UPDATE", "ASSIGN", "PROGRESS", "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT"];
const STATUSES = ["PENDING", "ACTIVE", "DONE"];
const MAX_LINE = 240;

function validWord(raw, limit) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(raw);
}

function decodeLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { command: "", tokens: [], error: "EMPTY_LINE" };
  }
  if (text.length > MAX_LINE) {
    return { command: "", tokens: [], error: "SYNTAX" };
  }
  const parts = text.split(/\s+/);
  const command = parts[0];
  if (!COMMANDS.includes(command)) {
    return { command: "", tokens: [], error: "SYNTAX" };
  }
  const seen = {};
  const tokens = [];
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const equals = part.indexOf("=");
    if (equals <= 0 || equals !== part.lastIndexOf("=")) {
      return { command: "", tokens: [], error: "ARG" };
    }
    const key = part.slice(0, equals);
    if (seen[key]) {
      return { command: "", tokens: [], error: "ARG" };
    }
    seen[key] = true;
    tokens.push({ key, raw: part.slice(equals + 1) });
  }
  return { command, tokens, error: "" };
}

function tokenMap(tokens) {
  const values = {};
  for (const token of tokens) {
    values[token.key] = token.raw;
  }
  return values;
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !/^[+-]?\d+$/.test(raw)) {
    return null;
  }
  const digits = raw[0] === "+" || raw[0] === "-" ? raw.slice(1) : raw;
  if (digits.length === 0 || digits.length > 9) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(raw, limit = 16) {
  return validWord(raw, limit) ? raw : null;
}

function parseOwner(raw) {
  return validWord(raw, 12) ? raw : null;
}

function parseStatus(raw) {
  return STATUSES.includes(raw) ? raw : null;
}

function requireKeys(values, required, allowed) {
  for (const key of required) {
    if (!(key in values)) {
      return "ARG";
    }
  }
  for (const key of Object.keys(values)) {
    if (!allowed.includes(key)) {
      return "ARG";
    }
  }
  return "";
}

module.exports = {
  decodeLine, tokenMap, parseInteger, parseId, parseOwner, parseStatus, requireKeys,
};
