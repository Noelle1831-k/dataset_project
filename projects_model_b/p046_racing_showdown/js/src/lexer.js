"use strict";

const NAME_RE = /^[A-Za-z0-9_]+$/;
const INT_RE = /^-?[0-9]+$/;
const MAX_ARGS = 8;
const MAX_TOKEN = 64;
const MAX_NAME = 31;

function parseLine(raw) {
  const text = raw.trim();
  if (!text) {
    return { line: null, code: "SYNTAX" };
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!NAME_RE.test(command) || command.length > MAX_TOKEN) {
    return { line: null, code: "SYNTAX" };
  }
  const pairs = {};
  for (const token of parts.slice(1)) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq !== token.lastIndexOf("=") || token.length > MAX_TOKEN) {
      return { line: null, code: "SYNTAX" };
    }
    const key = token.slice(0, eq).toLowerCase();
    const value = token.slice(eq + 1);
    if (!NAME_RE.test(key) || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { line: null, code: "SYNTAX" };
    }
    pairs[key] = value;
  }
  if (Object.keys(pairs).length > MAX_ARGS) {
    return { line: null, code: "SYNTAX" };
  }
  return { line: { command, pairs }, code: null };
}

function checkKeys(line, allowed) {
  for (const key of Object.keys(line.pairs)) {
    if (!allowed.includes(key)) {
      return "SYNTAX";
    }
  }
  return null;
}

function getName(line, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(line.pairs, key)) {
    return required ? [null, "SYNTAX"] : ["", null];
  }
  const value = line.pairs[key];
  if (value.length > MAX_NAME || !NAME_RE.test(value)) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function getInt(line, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(line.pairs, key)) {
    return required ? [null, "SYNTAX"] : [0, null];
  }
  const text = line.pairs[key];
  if (!INT_RE.test(text) || text.length > 18) {
    return [null, "RANGE"];
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function getChoice(line, key, choices, required = true) {
  if (!Object.prototype.hasOwnProperty.call(line.pairs, key)) {
    return required ? [null, "SYNTAX"] : ["", null];
  }
  const value = line.pairs[key].toUpperCase();
  for (const choice of choices) {
    if (value === choice.toUpperCase()) {
      return [choice, null];
    }
  }
  return [null, "RANGE"];
}

module.exports = { parseLine, checkKeys, getName, getInt, getChoice, MAX_NAME };
