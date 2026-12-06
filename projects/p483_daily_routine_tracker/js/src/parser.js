"use strict";

class AppError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function needArgs(argv, count) {
  if (argv.length !== count) {
    throw new AppError("ERR ARGS");
  }
  return argv;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseIntStrict(raw, low, high) {
  if (raw === undefined || raw === null) {
    throw new AppError("ERR ARGS");
  }
  const text = String(raw).trim();
  if (text.length === 0 || text.length > 12) {
    throw new AppError("ERR ARGS");
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    throw new AppError("ERR ARGS");
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) {
      throw new AppError("ERR ARGS");
    }
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    throw new AppError("ERR RANGE");
  }
  return value;
}

function parseId(raw) {
  if (raw === undefined || raw.length < 1 || raw.length > 16) {
    throw new AppError("ERR ID");
  }
  if (!/^[A-Za-z0-9_]+$/.test(raw)) {
    throw new AppError("ERR ID");
  }
  return raw;
}

function parseName(raw) {
  if (raw === undefined || raw.length < 1 || raw.length > 32) {
    throw new AppError("ERR NAME");
  }
  for (let i = 0; i < raw.length; i += 1) {
    const code = raw.charCodeAt(i);
    if (code < 33 || code > 126) {
      throw new AppError("ERR NAME");
    }
  }
  return raw;
}

function parseStatus(raw) {
  if (raw === "OK") {
    return true;
  }
  if (raw === "SKIP") {
    return false;
  }
  throw new AppError("ERR ARGS");
}

module.exports = {
  AppError,
  tokenize,
  needArgs,
  parseIntStrict,
  parseId,
  parseName,
  parseStatus,
};
