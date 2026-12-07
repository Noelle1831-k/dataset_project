"use strict";

const ID_RE = /^[A-Za-z0-9_]{1,16}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,24}$/;
const SORT_KEYS = new Set(["id", "minutes", "vocab", "grammar", "progress"]);

function splitLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isId(value) {
  return ID_RE.test(value);
}

function isName(value) {
  return NAME_RE.test(value);
}

function toInt(value, low, high) {
  if (!/^-?[0-9]+$/.test(value)) {
    return undefined;
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return undefined;
  }
  return number;
}

function decodePair(token) {
  const index = token.indexOf("=");
  if (index <= 0 || index === token.length - 1) {
    return undefined;
  }
  return { key: token.slice(0, index), value: token.slice(index + 1) };
}

function decodeOptions(tokens) {
  const options = {};
  for (const token of tokens) {
    const pair = decodePair(token);
    if (pair === undefined || Object.prototype.hasOwnProperty.call(options, pair.key)) {
      return undefined;
    }
    options[pair.key] = pair.value;
  }
  return options;
}

function parseSort(value) {
  return SORT_KEYS.has(value) ? value : undefined;
}

function parseDirection(value) {
  return value === "asc" || value === "desc" ? value : undefined;
}

function parseStatus(value) {
  return value === "active" || value === "paused" ? value : undefined;
}

module.exports = { splitLine, isId, isName, toInt, decodePair,
  decodeOptions, parseSort, parseDirection, parseStatus };
