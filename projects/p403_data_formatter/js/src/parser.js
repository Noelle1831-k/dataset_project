"use strict";

const OPS = ["EQ", "NE", "LT", "LE", "GT", "GE"];
const NUM_FIELDS = ["id", "score", "active"];
const STR_FIELDS = ["name", "city"];

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return { command: "", args: [] };
  }
  const tokens = trimmed.split(/\s+/);
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseInteger(text) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  return parseInt(text, 10);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function isWord(text) {
  return typeof text === "string" && /^[A-Za-z0-9_-]{1,20}$/.test(text);
}

function parseId(text) {
  const value = parseInteger(text);
  return inRange(value, 1, 1000000) ? value : null;
}

function parseScore(text) {
  const value = parseInteger(text);
  return inRange(value, 0, 1000) ? value : null;
}

function parseActive(text) {
  const value = parseInteger(text);
  return inRange(value, 0, 1) ? value : null;
}

function parsePct(text) {
  const value = parseInteger(text);
  return inRange(value, 0, 200) ? value : null;
}

module.exports = {
  OPS,
  NUM_FIELDS,
  STR_FIELDS,
  splitLine,
  parseInteger,
  inRange,
  isWord,
  parseId,
  parseScore,
  parseActive,
  parsePct,
};
