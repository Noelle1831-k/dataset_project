"use strict";

const fs = require("fs");

const NUM_LIMIT = 999999999;
const ID_LIMIT = 16;
const ID_PATTERN = /^[A-Za-z0-9_]+$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new LexError(code);
}

function splitLine(raw) {
  const parts = String(raw).trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function decodeInt(token) {
  if (typeof token !== "string" || token.length === 0) {
    fail("ARGS");
  }
  const body = token[0] === "-" ? token.slice(1) : token;
  if (body.length === 0 || body.length > 9) {
    fail("ARGS");
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      fail("ARGS");
    }
  }
  const value = parseInt(token, 10);
  if (Number.isNaN(value)) {
    fail("ARGS");
  }
  if (value < -NUM_LIMIT || value > NUM_LIMIT) {
    fail("RANGE");
  }
  return value;
}

function decodeId(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > ID_LIMIT) {
    fail("ARGS");
  }
  if (!ID_PATTERN.test(token)) {
    fail("ARGS");
  }
  return token;
}

function decodeUint(token, low, high) {
  const value = decodeInt(token);
  if (value < low || value > high) {
    fail("RANGE");
  }
  return value;
}

function readLines() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  if (lines.length > 0 && lines[lines.length - 1] === "") {
    lines.pop();
  }
  return lines;
}

module.exports = { LexError, fail, splitLine, decodeInt, decodeId, decodeUint, readLines };
