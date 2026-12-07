"use strict";

const MAX_OBJECTIVES = 4;
const MAX_REWARD = 100000;
const MAX_TARGET = 1000;
const MAX_AMOUNT = 1000;
const MAX_ROLLBACK = 100;
const MAX_LIMIT = 50;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || token.length === 0) {
    throw new LexError("SYNTAX");
  }
  let sign = 1;
  let digits = token;
  if (token[0] === "+" || token[0] === "-") {
    sign = token[0] === "-" ? -1 : 1;
    digits = token.slice(1);
  }
  if (digits.length === 0 || !/^[0-9]+$/.test(digits)) {
    throw new LexError("SYNTAX");
  }
  if (digits.length > 1 && digits[0] === "0") {
    throw new LexError("SYNTAX");
  }
  if (sign === -1 && digits === "0") {
    throw new LexError("SYNTAX");
  }
  const value = sign * Number(digits);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function validQuestId(token) {
  return /^[A-Za-z0-9][A-Za-z0-9_-]{0,15}$/.test(token);
}

function parseQuestId(token) {
  if (!validQuestId(token)) {
    throw new LexError("ARG");
  }
  return token;
}

function parseTargets(token) {
  const parts = token.split(",");
  if (parts.length < 1 || parts.length > MAX_OBJECTIVES) {
    throw new LexError("ARG");
  }
  return parts.map((part) => parseInteger(part, 1, MAX_TARGET));
}

function splitKeyValue(token) {
  const pieces = token.split("=");
  if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
    throw new LexError("SYNTAX");
  }
  return { key: pieces[0], value: pieces[1] };
}

function parseFilters(tokens) {
  const allowed = ["status", "min", "max", "sort", "dir", "limit"];
  const raw = {};
  for (const token of tokens) {
    const pair = splitKeyValue(token);
    if (!allowed.includes(pair.key)) {
      throw new LexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(raw, pair.key)) {
      throw new LexError("SYNTAX");
    }
    raw[pair.key] = pair.value;
  }
  const result = { status: null, min: 0, max: MAX_REWARD, sort: "id", dir: "asc", limit: MAX_LIMIT };
  if (raw.status !== undefined) {
    if (!["ACTIVE", "READY", "COMPLETED"].includes(raw.status)) {
      throw new LexError("ARG");
    }
    result.status = raw.status;
  }
  if (raw.min !== undefined) result.min = parseInteger(raw.min, 0, MAX_REWARD);
  if (raw.max !== undefined) result.max = parseInteger(raw.max, 0, MAX_REWARD);
  if (result.min > result.max) throw new LexError("ARG");
  if (raw.sort !== undefined) {
    if (!["reward", "progress", "id"].includes(raw.sort)) throw new LexError("ARG");
    result.sort = raw.sort;
  }
  if (raw.dir !== undefined) {
    if (!["asc", "desc"].includes(raw.dir)) throw new LexError("ARG");
    result.dir = raw.dir;
  }
  if (raw.limit !== undefined) result.limit = parseInteger(raw.limit, 1, MAX_LIMIT);
  return result;
}

module.exports = { LexError, tokenize, parseInteger, parseQuestId, validQuestId,
  parseTargets, splitKeyValue, parseFilters, MAX_OBJECTIVES, MAX_REWARD,
  MAX_TARGET, MAX_AMOUNT, MAX_ROLLBACK, MAX_LIMIT };
