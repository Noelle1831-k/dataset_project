"use strict";

const MAX_I64 = 9223372036854775807;

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  return parts.map((part) => {
    const eq = part.indexOf("=");
    if (eq < 0) {
      return { raw: part, key: part, value: null };
    }
    return { raw: part, key: part.slice(0, eq), value: part.slice(eq + 1) };
  });
}

function parseArgs(tokens) {
  let command = "";
  const params = Object.create(null);
  for (const token of tokens) {
    if (token.value === null) {
      if (command === "") {
        command = token.raw.toUpperCase();
      }
    } else {
      params[token.key.toLowerCase()] = token.value;
    }
  }
  return { command, params };
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value > MAX_I64 || value < -MAX_I64) {
    return null;
  }
  return value;
}

function argInt(params, name) {
  if (!(name in params)) {
    return { value: 0, ok: false };
  }
  const value = parseIntStrict(params[name]);
  return { value: value === null ? 0 : value, ok: value !== null };
}

function argText(params, name) {
  const value = params[name];
  return typeof value === "string" ? value.trim().toLowerCase() : "";
}

function idiv(a, b) {
  if (b === 0) {
    return 0;
  }
  return Math.trunc(a / b);
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  MAX_I64, splitLine, parseArgs, parseIntStrict, argInt, argText, idiv, clamp,
};
