"use strict";

const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

function splitLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isIdentifier(token) {
  return typeof token === "string" && token.length >= 1 &&
    token.length <= 32 && ID_PATTERN.test(token);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^[+]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseFields(tokens, bounds) {
  const fields = {};
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 1) return null;
    const key = token.slice(0, split);
    const raw = token.slice(split + 1);
    if (!(key in bounds) || key in fields) return null;
    const value = parseInteger(raw, bounds[key][0], bounds[key][1]);
    if (value === null) return null;
    fields[key] = value;
  }
  return fields;
}

module.exports = { splitLine, isIdentifier, parseInteger, parseFields };
