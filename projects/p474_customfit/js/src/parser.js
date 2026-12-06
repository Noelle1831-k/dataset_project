"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const GOALS = ["strength", "cardio", "mobility", "loss"];
const CATEGORIES = ["strength", "cardio", "mobility"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const tokens = [];
  for (const part of parts) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function validId(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 16) {
    return false;
  }
  let index = 0;
  while (index < token.length) {
    if (!ID_CHARS.includes(token[index])) {
      return false;
    }
    index += 1;
  }
  return true;
}

function validName(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > 24) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    if (!ID_CHARS.includes(token[index])) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let index = 0;
  if (token[0] === "+" || token[0] === "-") {
    index = 1;
    if (token.length === 1) {
      return null;
    }
  }
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    index += 1;
  }
  return Number(token);
}

function inRange(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseProfile(args) {
  if (args.length !== 4) {
    return [null, "ARG_COUNT"];
  }
  if (!validId(args[0])) {
    return [null, "INVALID_ID"];
  }
  const level = inRange(args[1], 1, 10);
  if (level === null) {
    return [null, "INVALID_LEVEL"];
  }
  if (!GOALS.includes(args[2])) {
    return [null, "INVALID_GOAL"];
  }
  const minutes = inRange(args[3], 15, 180);
  if (minutes === null) {
    return [null, "INVALID_MINUTES"];
  }
  return [{ uid: args[0], level, goal: args[2], minutes }, null];
}

function parseAdd(args) {
  if (args.length !== 5) {
    return [null, "ARG_COUNT"];
  }
  if (!validId(args[0])) {
    return [null, "INVALID_ID"];
  }
  if (!validName(args[1])) {
    return [null, "INVALID_NAME"];
  }
  if (!CATEGORIES.includes(args[2])) {
    return [null, "INVALID_CATEGORY"];
  }
  const intensity = inRange(args[3], 1, 10);
  if (intensity === null) {
    return [null, "INVALID_INTENSITY"];
  }
  const duration = inRange(args[4], 5, 120);
  if (duration === null) {
    return [null, "INVALID_DURATION"];
  }
  return [{ eid: args[0], name: args[1], category: args[2], intensity, duration }, null];
}

function parseLog(args) {
  if (args.length !== 4) {
    return [null, "ARG_COUNT"];
  }
  if (!validId(args[0]) || !validId(args[1])) {
    return [null, "INVALID_ID"];
  }
  const day = inRange(args[2], 1, 366);
  if (day === null) {
    return [null, "INVALID_DAY"];
  }
  const minutes = inRange(args[3], 1, 240);
  if (minutes === null) {
    return [null, "INVALID_MINUTES"];
  }
  return [{ uid: args[0], eid: args[1], day, minutes }, null];
}

function parseQuery(args) {
  if (args.length !== 2) {
    return [null, "ARG_COUNT"];
  }
  if (!validId(args[0])) {
    return [null, "INVALID_ID"];
  }
  if (args[1] !== "all" && !CATEGORIES.includes(args[1])) {
    return [null, "INVALID_CATEGORY"];
  }
  return [{ uid: args[0], category: args[1] }, null];
}

module.exports = {
  tokenize,
  validId,
  validName,
  parseProfile,
  parseAdd,
  parseLog,
  parseQuery,
};
