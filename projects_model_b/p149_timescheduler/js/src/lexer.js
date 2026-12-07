"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const ID_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;
const SORT_KEYS = ["id", "title", "priority", "duration", "start"];

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseInteger(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) throw new CommandError("SYNTAX");
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

function parseId(text) {
  if (!ID_PATTERN.test(text)) throw new CommandError("SYNTAX");
  return text;
}

function parseTitle(text) {
  if (!ID_PATTERN.test(text)) throw new CommandError("SYNTAX");
  return text;
}

function parseStatus(text) {
  const value = text.toUpperCase();
  if (!["PENDING", "ACTIVE", "DONE"].includes(value)) {
    throw new CommandError("RANGE");
  }
  return value;
}

function splitKeyValue(text) {
  const pieces = text.split("=");
  if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
    throw new CommandError("SYNTAX");
  }
  return [pieces[0].toLowerCase(), pieces[1]];
}

function decodeFilterKey(key) {
  if (key.endsWith(">")) return [key.slice(0, -1), ">="];
  if (key.endsWith("<")) return [key.slice(0, -1), "<="];
  return [key, "="];
}

function parseFilterArgs(tokens) {
  if (tokens.length === 0) throw new CommandError("SYNTAX");
  const criteria = { sort: "id", order: "asc", limit: 100, pmin: 0, pmax: 100 };
  const seen = new Set();
  for (const token of tokens) {
    let [key, value] = splitKeyValue(token);
    let op = "=";
    [key, op] = decodeFilterKey(key);
    if (seen.has(key)) throw new CommandError("SYNTAX");
    seen.add(key);
    if (key === "status") {
      if (op !== "=") throw new CommandError("SYNTAX");
      criteria.status = parseStatus(value);
    } else if (key === "scheduled") {
      if (op !== "=" || !["yes", "no"].includes(value.toLowerCase())) {
        throw new CommandError("SYNTAX");
      }
      criteria.scheduled = value.toLowerCase() === "yes";
    } else if (key === "priority") {
      const number = parseInteger(value, 0, 100);
      if (op === "=") {
        criteria.pmin = number;
        criteria.pmax = number;
      } else if (op === ">=") {
        criteria.pmin = number;
      } else if (op === "<=") {
        criteria.pmax = number;
      } else {
        criteria.pmax = number - 1;
      }
    } else if (key === "sort") {
      if (op !== "=" || !SORT_KEYS.includes(value.toLowerCase())) {
        throw new CommandError("SYNTAX");
      }
      criteria.sort = value.toLowerCase();
    } else if (key === "order") {
      if (op !== "=" || !["asc", "desc"].includes(value.toLowerCase())) {
        throw new CommandError("SYNTAX");
      }
      criteria.order = value.toLowerCase();
    } else if (key === "limit") {
      if (op !== "=") throw new CommandError("SYNTAX");
      criteria.limit = parseInteger(value, 1, 100);
    } else {
      throw new CommandError("SYNTAX");
    }
  }
  return criteria;
}

module.exports = {
  CommandError,
  tokenize,
  parseInteger,
  parseId,
  parseTitle,
  parseStatus,
  parseFilterArgs,
};
