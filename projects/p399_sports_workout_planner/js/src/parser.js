"use strict";

const SPORTS = ["RUN", "CYCLE", "STRENGTH", "SWIM", "HIIT"];
const GOALS = ["CUT", "BULK", "ENDURANCE", "RECOVERY"];
const TYPES = ["STRENGTH", "CARDIO", "MOBILITY"];

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length < 1 || token.length > 16) {
    return null;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!upper && !digit && ch !== "_" && ch !== "-") {
      return null;
    }
  }
  return token;
}

function parseChoice(token, choices) {
  if (choices.indexOf(token) < 0) {
    return null;
  }
  return token;
}

function parseQueryMode(tokens) {
  if (tokens.length < 2) {
    return { mode: null, args: [], error: "SYNTAX" };
  }
  const mode = tokens[1];
  if (mode === "LIST") {
    if (tokens.length === 2) {
      return { mode: mode, args: [], error: null };
    }
    if (tokens.length === 3) {
      const kind = parseChoice(tokens[2], TYPES);
      if (kind === null) {
        return { mode: mode, args: [], error: "BAD_TYPE" };
      }
      return { mode: mode, args: [kind], error: null };
    }
    return { mode: mode, args: [], error: "SYNTAX" };
  }
  if (mode === "TOP") {
    if (tokens.length !== 3) {
      return { mode: mode, args: [], error: "SYNTAX" };
    }
    return { mode: mode, args: [], error: null };
  }
  if (mode === "STATS" || mode === "TIPS") {
    if (tokens.length !== 2) {
      return { mode: mode, args: [], error: "SYNTAX" };
    }
    return { mode: mode, args: [], error: null };
  }
  return { mode: mode, args: [], error: "BAD_QUERY" };
}

module.exports = {
  SPORTS, GOALS, TYPES, splitLine, parseInteger,
  inRange, parseId, parseChoice, parseQueryMode,
};
