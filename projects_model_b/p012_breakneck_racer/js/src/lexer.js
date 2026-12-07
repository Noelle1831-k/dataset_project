"use strict";

const MAX_TOKENS = 12;
const MAX_LINE = 240;

class Fault extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const text = line.trim();
  if (text === "") {
    return { command: null, args: {} };
  }
  if (text.length > MAX_LINE) {
    throw new Fault("SYNTAX");
  }
  const words = text.split(/\s+/);
  if (words.length > MAX_TOKENS || !/^[A-Z]+$/.test(words[0])) {
    throw new Fault("SYNTAX");
  }
  const args = {};
  for (let index = 1; index < words.length; index += 1) {
    const word = words[index];
    const cut = word.indexOf("=");
    if (cut < 1 || cut === word.length - 1) {
      throw new Fault("SYNTAX");
    }
    const key = word.slice(0, cut);
    const raw = word.slice(cut + 1);
    if (!/^[a-z_]+$/.test(key) || Object.hasOwn(args, key)) {
      throw new Fault("SYNTAX");
    }
    args[key] = raw;
  }
  return { command: words[0], args };
}

function parseIntStrict(raw) {
  let sign = 1;
  let body = raw;
  if (body.startsWith("-")) {
    sign = -1;
    body = body.slice(1);
  }
  if (!/^[0-9]+$/.test(body)) {
    throw new Fault("ARG");
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value) || value < -2147483648 || value > 2147483647) {
    throw new Fault("ARG");
  }
  return value;
}

function intIn(raw, low, high) {
  const value = parseIntStrict(raw);
  if (value < low || value > high) {
    throw new Fault("RANGE");
  }
  return value;
}

function tokenIn(raw, low = 1, high = 15) {
  if (raw.length < low || raw.length > high || !/^[a-z0-9_-]+$/.test(raw)) {
    throw new Fault("ARG");
  }
  return raw;
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      throw new Fault("SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.hasOwn(args, key)) {
      throw new Fault("ARG");
    }
  }
}

module.exports = { Fault, parseLine, parseIntStrict, intIn, tokenIn, requireKeys };
