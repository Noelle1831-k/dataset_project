"use strict";

const { AppError } = require("./domain");

const COMMANDS = ["REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
  "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"];
const FILTER_KEYS = ["mode", "min_days", "max_days", "min_score", "sort", "order", "limit"];
const SORT_KEYS = ["id", "days", "budget", "score"];
const ORDERS = ["asc", "desc"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function resolveCommand(tokens) {
  if (tokens.length === 0 || !COMMANDS.includes(tokens[0])) {
    throw new AppError("CMD");
  }
  return tokens[0];
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const eq = token.indexOf("=");
    if (eq < 0) {
      throw new AppError("SYNTAX");
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (!allowed.includes(key) || value.length === 0 || Object.hasOwn(pairs, key)) {
      throw new AppError("ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^-?[0-9]+$/.test(text)) {
    throw new AppError("TYPE");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new AppError("RANGE");
  }
  return value;
}

function decodeWord(text, low, high) {
  if (text.length < low || text.length > high) {
    throw new AppError("RANGE");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new AppError("TYPE");
  }
  return text;
}

function decodeChoice(text, choices) {
  if (!choices.includes(text)) {
    throw new AppError("ARG");
  }
  return text;
}

function requireKey(pairs, key) {
  if (!Object.hasOwn(pairs, key)) {
    throw new AppError("ARG");
  }
  return pairs[key];
}

module.exports = { COMMANDS, FILTER_KEYS, SORT_KEYS, ORDERS, tokenize,
  resolveCommand, parsePairs, decodeInt, decodeWord, decodeChoice, requireKey };
