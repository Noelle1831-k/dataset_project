"use strict";

const ID_RE = /^[A-Za-z0-9_]{1,24}$/;
const INT_RE = /^-?[0-9]+$/;
const TEAMS = ["A", "B"];
const TYPES = ["LT", "MT", "HT"];
const KINDS = ["REP", "AMMO", "SHLD"];

class EngineError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseCommand(line) {
  const pieces = line.trim().split(/\s+/);
  if (pieces.length === 0 || pieces[0] === "") {
    return { command: "", args: [] };
  }
  return { command: pieces[0].toUpperCase(), args: pieces.slice(1) };
}

function parseIntStrict(token, low, high) {
  if (!INT_RE.test(token)) {
    throw new EngineError("ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new EngineError("ARG");
  }
  return value;
}

function parseId(token) {
  if (!ID_RE.test(token)) {
    throw new EngineError("ID");
  }
  return token;
}

function parseTeam(token) {
  const value = token.toUpperCase();
  if (!TEAMS.includes(value)) {
    throw new EngineError("TEAM");
  }
  return value;
}

function parseType(token) {
  const value = token.toUpperCase();
  if (!TYPES.includes(value)) {
    throw new EngineError("TYPE");
  }
  return value;
}

function parseKind(token) {
  const value = token.toUpperCase();
  if (!KINDS.includes(value)) {
    throw new EngineError("KIND");
  }
  return value;
}

function expectArgs(args, count) {
  if (args.length !== count) {
    throw new EngineError("SYNTAX");
  }
}

module.exports = {
  EngineError,
  parseCommand,
  parseIntStrict,
  parseId,
  parseTeam,
  parseType,
  parseKind,
  expectArgs,
};
