"use strict";

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const KIND_BY_NAME = { room: 1, corridor: 2, trap: 3, treasure: 4 };
const KIND_NAMES = ["room", "corridor", "trap", "treasure"];

function splitLine(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === "") {
    throw new CliError("INT");
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    throw new CliError("INT");
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < -1000000 || value > 1000000) {
    throw new CliError("INT");
  }
  return value;
}

function validId(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 12) {
    return false;
  }
  if (token[0] < "a" || token[0] > "z") {
    return false;
  }
  for (let i = 1; i < token.length; i += 1) {
    const ch = token[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || digit || ch === "_")) {
      return false;
    }
  }
  return true;
}

function parseKind(token) {
  const kind = KIND_BY_NAME[token];
  if (kind === undefined) {
    throw new CliError("TYPE");
  }
  return kind;
}

function kindName(kind) {
  if (kind < 1 || kind > 4) {
    return "unknown";
  }
  return KIND_NAMES[kind - 1];
}

module.exports = { CliError, KIND_BY_NAME, KIND_NAMES, splitLine, parseInteger, validId, parseKind, kindName };
