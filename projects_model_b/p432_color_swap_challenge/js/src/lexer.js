"use strict";

const KNOWN_COMMANDS = new Set(["INIT", "SWAP", "UNDO", "FILTER", "BOARD", "STATS", "QUIT", "EXIT"]);
const MAX_LINE_TOKENS = 300;
const INT_LIMIT = 1000000;

function tokenizeLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function decodeInt(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function commandArity(command) {
  if (["UNDO", "BOARD", "STATS", "QUIT", "EXIT"].includes(command)) {
    return 0;
  }
  if (command === "SWAP") {
    return 4;
  }
  if (command === "FILTER") {
    return 1;
  }
  return command === "INIT" ? -1 : 0;
}

function parseLine(line) {
  const tokens = tokenizeLine(line);
  if (tokens.length === 0) {
    return { blank: true, command: "", args: [], error: null };
  }
  const command = tokens[0].toUpperCase();
  if (tokens.length > MAX_LINE_TOKENS) {
    return { blank: false, command, args: [], error: "SYNTAX" };
  }
  if (!KNOWN_COMMANDS.has(command)) {
    return { blank: false, command, args: [], error: "UNKNOWN_CMD" };
  }
  const args = [];
  for (let index = 1; index < tokens.length; index += 1) {
    const value = decodeInt(tokens[index]);
    if (value === null) {
      return { blank: false, command, args: [], error: "SYNTAX" };
    }
    args.push(value);
  }
  return { blank: false, command, args, error: null };
}

module.exports = { parseLine, decodeInt, tokenizeLine, commandArity };
