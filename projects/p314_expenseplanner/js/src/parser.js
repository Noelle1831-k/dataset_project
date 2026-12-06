"use strict";

const MAX_ID = 1000000000;
const MAX_AMOUNT = 1000000000;
const MAX_DAY = 10000;
const MAX_K = 1000000;
const MAX_LIMIT = 1000000000;
const MAX_CATEGORY_LENGTH = 20;
const OPERATIONS = new Set(["ADD", "UPDATE", "DELETE", "BUDGET", "QUERY",
  "TOP", "REPORT", "UNDO", "QUIT"]);

function parseSignedInt(token) {
  if (!token || !/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function normalizeCategory(token, allowAll = false) {
  if (!token) {
    return null;
  }
  const lowered = token.toLowerCase();
  if (lowered === "all") {
    return allowAll ? "ALL" : null;
  }
  if (!/^[a-z0-9][a-z0-9_-]{0,19}$/.test(lowered)) {
    return null;
  }
  return lowered;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function error(code) {
  return { op: "ERROR", code };
}

function parseLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return { op: "EMPTY" };
  }
  const parts = trimmed.split(/\s+/);
  const word = parts[0].toUpperCase();
  if (!OPERATIONS.has(word)) {
    return error("ERR CMD");
  }
  if (word === "QUIT") {
    return parts.length === 1 ? { op: "QUIT" } : error("ERR ARG");
  }
  if (word === "UNDO") {
    return parts.length === 1 ? { op: "UNDO" } : error("ERR ARG");
  }
  if (word === "ADD" || word === "UPDATE") {
    if (parts.length !== 5) {
      return error("ERR ARG");
    }
    const id = parseSignedInt(parts[1]);
    const category = normalizeCategory(parts[2]);
    const amount = parseSignedInt(parts[3]);
    const day = parseSignedInt(parts[4]);
    if (id === null || category === null || amount === null || day === null) {
      return error("ERR ARG");
    }
    if (!inRange(id, 1, MAX_ID) || !inRange(amount, 0, MAX_AMOUNT)) {
      return error("ERR RANGE");
    }
    if (!inRange(day, 0, MAX_DAY)) {
      return error("ERR RANGE");
    }
    return { op: word, id, category, amount, day };
  }
  if (word === "DELETE") {
    if (parts.length !== 2) {
      return error("ERR ARG");
    }
    const id = parseSignedInt(parts[1]);
    if (id === null) {
      return error("ERR ARG");
    }
    if (!inRange(id, 1, MAX_ID)) {
      return error("ERR RANGE");
    }
    return { op: "DELETE", id };
  }
  if (word === "BUDGET") {
    if (parts.length !== 3) {
      return error("ERR ARG");
    }
    const category = normalizeCategory(parts[1]);
    const limit = parseSignedInt(parts[2]);
    if (category === null || limit === null) {
      return error("ERR ARG");
    }
    if (!inRange(limit, 0, MAX_LIMIT)) {
      return error("ERR RANGE");
    }
    return { op: "BUDGET", category, limit };
  }
  if (word === "QUERY" || word === "TOP") {
    if (parts.length !== 4) {
      return error("ERR ARG");
    }
    const category = word === "QUERY"
      ? normalizeCategory(parts[1], true) : "ALL";
    const count = word === "TOP" ? parseSignedInt(parts[1]) : null;
    const start = parseSignedInt(parts[2]);
    const end = parseSignedInt(parts[3]);
    if ((word === "QUERY" && category === null) || start === null ||
        end === null || (word === "TOP" && count === null)) {
      return error("ERR ARG");
    }
    if (word === "TOP" && !inRange(count, 1, MAX_K)) {
      return error("ERR RANGE");
    }
    if (!inRange(start, 0, MAX_DAY) || !inRange(end, 0, MAX_DAY)) {
      return error("ERR RANGE");
    }
    if (start > end) {
      return error("ERR RANGE");
    }
    if (word === "TOP") {
      return { op: "TOP", k: count, start, end };
    }
    return { op: "QUERY", category, start, end };
  }
  if (word === "REPORT") {
    if (parts.length !== 3) {
      return error("ERR ARG");
    }
    const start = parseSignedInt(parts[1]);
    const end = parseSignedInt(parts[2]);
    if (start === null || end === null) {
      return error("ERR ARG");
    }
    if (!inRange(start, 0, MAX_DAY) || !inRange(end, 0, MAX_DAY)) {
      return error("ERR RANGE");
    }
    if (start > end) {
      return error("ERR RANGE");
    }
    return { op: "REPORT", start, end };
  }
  return error("ERR CMD");
}

module.exports = {
  MAX_ID, MAX_AMOUNT, MAX_DAY, MAX_K, MAX_LIMIT,
  parseSignedInt, normalizeCategory, inRange, parseLine,
};
