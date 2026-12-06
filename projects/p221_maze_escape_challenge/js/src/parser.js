"use strict";

const COMMANDS = ["INIT", "MOVE", "UNDO", "STATE", "MAP", "RANK", "STATS", "QUIT"];
const DIRECTIONS = ["N", "S", "E", "W"];

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isInteger(value)) {
    return null;
  }
  return value;
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return { name: null, args: [], error: null };
  }
  const name = tokens[0].toUpperCase();
  if (!COMMANDS.includes(name)) {
    return { name, args: tokens.slice(1), error: "CMD" };
  }
  const args = tokens.slice(1);
  const arities = { INIT: 1, MOVE: 1, UNDO: 0, STATE: 0, MAP: 4, RANK: 1, STATS: 0, QUIT: 0 };
  if (args.length !== arities[name]) {
    return { name, args, error: "SYNTAX" };
  }
  return { name, args, error: null };
}

function parseLevel(token) {
  const value = parseInteger(token);
  if (value === null || value < 1 || value > 5) {
    return null;
  }
  return value;
}

function parseDirection(token) {
  const value = token.toUpperCase();
  if (!DIRECTIONS.includes(value)) {
    return null;
  }
  return value;
}

function parsePositive(token, maximum) {
  const value = parseInteger(token);
  if (value === null || value < 1 || value > maximum) {
    return null;
  }
  return value;
}

module.exports = {
  COMMANDS,
  DIRECTIONS,
  splitLine,
  parseInteger,
  parseCommand,
  parseLevel,
  parseDirection,
  parsePositive,
};
