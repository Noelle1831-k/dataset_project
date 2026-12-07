"use strict";

const ID_RE = /^[a-z0-9_]{1,16}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,24}$/;
const INT_RE = /^[+-]?\d+$/;
const DEC10_RE = /^[+-]?\d+(?:\.[0-9])?$/;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeArgs(tokens) {
  const args = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return null;
    }
    args[key] = value;
  }
  return args;
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    return undefined;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function parseDecimal10(text, low, high) {
  if (typeof text !== "string" || !DEC10_RE.test(text)) {
    return undefined;
  }
  const negative = text.startsWith("-");
  const body = text.replace(/^[+-]/, "");
  const pieces = body.split(".");
  const whole = parseInt(pieces[0], 10);
  const fraction = pieces.length === 2 ? parseInt(pieces[1], 10) : 0;
  let value = whole * 10 + fraction;
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    return undefined;
  }
  return value;
}

function validId(text) {
  return typeof text === "string" && ID_RE.test(text);
}

function validName(text) {
  return typeof text === "string" && NAME_RE.test(text);
}

function exactKeys(args, required, optional = []) {
  if (args === null || typeof args !== "object") {
    return false;
  }
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      return false;
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return false;
    }
  }
  return true;
}

module.exports = {
  tokenize,
  decodeArgs,
  parseInteger,
  parseDecimal10,
  validId,
  validName,
  exactKeys,
};
