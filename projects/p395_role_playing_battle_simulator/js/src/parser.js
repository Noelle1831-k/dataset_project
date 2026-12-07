"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isId(text) {
  return /^[A-Za-z0-9_]{1,16}$/.test(text);
}

function parseIntStrict(text, low, high) {
  if (!/^-?(0|[1-9][0-9]*)$/.test(text)) {
    throw new ParseError("ERR_VALUE");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("ERR_VALUE");
  }
  return value;
}

function parseTeam(text, allowAll) {
  if (text === "A" || text === "B" || (allowAll && text === "ALL")) {
    return text;
  }
  throw new ParseError("ERR_TEAM");
}

function parseStatus(text) {
  if (text === "ALIVE" || text === "DEAD" || text === "ALL") {
    return text;
  }
  throw new ParseError("ERR_STATUS");
}

function parseAdd(args) {
  if (args.length !== 6) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  if (!isId(args[0])) {
    throw new ParseError("ERR_ID");
  }
  const team = parseTeam(args[1], false);
  const hp = parseIntStrict(args[2], 1, 5000);
  const atk = parseIntStrict(args[3], 0, 1000);
  const def = parseIntStrict(args[4], 0, 1000);
  const spd = parseIntStrict(args[5], 0, 1000);
  return { id: args[0], team, hp, atk, def, spd };
}

function parseUpdate(args) {
  if (args.length !== 3) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  if (!isId(args[0])) {
    throw new ParseError("ERR_ID");
  }
  const field = args[1];
  if (!["hp", "atk", "def", "spd", "team"].includes(field)) {
    throw new ParseError("ERR_FIELD");
  }
  let value;
  if (field === "team") {
    value = parseTeam(args[2], false);
  } else if (field === "hp") {
    value = parseIntStrict(args[2], 1, 5000);
  } else {
    value = parseIntStrict(args[2], 0, 1000);
  }
  return { id: args[0], field, value };
}

function parseQuery(args) {
  if (args.length !== 2) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  return { team: parseTeam(args[0], true), status: parseStatus(args[1]) };
}

function parseRank(args) {
  if (args.length !== 1) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  return parseIntStrict(args[0], 1, 64);
}

function parseStats(args) {
  if (args.length !== 1) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  return parseTeam(args[0], true);
}

module.exports = {
  ParseError, tokenize, isId, parseIntStrict, parseTeam, parseStatus,
  parseAdd, parseUpdate, parseQuery, parseRank, parseStats,
};
