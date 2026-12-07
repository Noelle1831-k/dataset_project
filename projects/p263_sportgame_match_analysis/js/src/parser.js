"use strict";

class AppError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

class ParseError extends AppError {}

function parseInteger(text) {
  if (text.length === 0) {
    throw new ParseError("ARG");
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    throw new ParseError("ARG");
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new ParseError("ARG");
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    throw new ParseError("RANGE");
  }
  if (value < -2147483648 || value > 2147483647) {
    throw new ParseError("RANGE");
  }
  return value;
}

function requireInteger(text, low, high) {
  const value = parseInteger(text);
  if (value < low || value > high) {
    throw new ParseError("RANGE");
  }
  return value;
}

function parseToken(text, limit) {
  if (text.length === 0 || text.length > limit) {
    throw new ParseError("ARG");
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "_" && ch !== "-") {
      throw new ParseError("ARG");
    }
  }
  return text;
}

function parseSport(text) {
  if (text.length === 0 || text.length > 16) {
    throw new ParseError("ARG");
  }
  for (let index = 0; index < text.length; index += 1) {
    if (text[index] < "a" || text[index] > "z") {
      throw new ParseError("ARG");
    }
  }
  return text;
}

function parseAdd(args) {
  if (args.length !== 7) {
    throw new ParseError("SYNTAX");
  }
  return {
    id: parseToken(args[0], 24),
    sport: parseSport(args[1]),
    player: parseToken(args[2], 32),
    goals: requireInteger(args[3], 0, 99),
    assists: requireInteger(args[4], 0, 99),
    minutes: requireInteger(args[5], 0, 240),
    rating: requireInteger(args[6], 0, 100),
  };
}

function parseUpdate(args) {
  if (args.length !== 5) {
    throw new ParseError("SYNTAX");
  }
  return {
    id: parseToken(args[0], 24),
    goals: requireInteger(args[1], 0, 99),
    assists: requireInteger(args[2], 0, 99),
    minutes: requireInteger(args[3], 0, 240),
    rating: requireInteger(args[4], 0, 100),
  };
}

function parseId(args) {
  if (args.length !== 1) {
    throw new ParseError("SYNTAX");
  }
  return parseToken(args[0], 24);
}

function parseList(args) {
  if (args.length > 2) {
    throw new ParseError("SYNTAX");
  }
  const sport = args.length > 0 ? parseSport(args[0]) : null;
  const minimum = args.length === 2 ? requireInteger(args[1], 0, 100) : null;
  return { sport, minimum };
}

function parseTop(args) {
  if (args.length < 1 || args.length > 2) {
    throw new ParseError("SYNTAX");
  }
  const limit = requireInteger(args[0], 1, 1000);
  const sport = args.length === 2 ? parseSport(args[1]) : null;
  return { limit, sport };
}

function parseStats(args) {
  if (args.length > 1) {
    throw new ParseError("SYNTAX");
  }
  return args.length === 1 ? parseSport(args[0]) : null;
}

module.exports = {
  AppError,
  ParseError,
  parseAdd,
  parseId,
  parseInteger,
  parseList,
  parseSport,
  parseStats,
  parseToken,
  parseTop,
  parseUpdate,
  requireInteger,
};
