"use strict";

function tokenize(line) {
  if (line === null || line === undefined) {
    return [];
  }
  const text = String(line).trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text) {
  if (text === null || text === undefined || text === "") {
    return null;
  }
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (value > 2147483647 || value < -2147483648) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  const value = parseInteger(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseNonNegative(text) {
  const value = parseInteger(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parsePercent(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > 100) {
    return null;
  }
  return value;
}

function parseTeam(text) {
  if (text === null || text === undefined) {
    return null;
  }
  if (text.length === 0 || text.length > 30) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (/\s/.test(text[i])) {
      return null;
    }
  }
  return text;
}

const FIELDS = ["team", "goals", "assists", "shots", "possession"];
const MUTATIONS = ["ADD", "UPDATE", "DELETE", "GOAL"];
const COMMANDS = ["ADD", "UPDATE", "DELETE", "GOAL", "QUERY", "TOP", "STATS", "UNDO"];

function isField(name) {
  return FIELDS.indexOf(name) >= 0;
}

function isMutation(name) {
  return MUTATIONS.indexOf(name) >= 0;
}

function isCommand(name) {
  return COMMANDS.indexOf(name) >= 0;
}

module.exports = {
  tokenize,
  parseInteger,
  parsePositive,
  parseNonNegative,
  parsePercent,
  parseTeam,
  isField,
  isMutation,
  isCommand,
  FIELDS,
  MUTATIONS,
  COMMANDS,
};
