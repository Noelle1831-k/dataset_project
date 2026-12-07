"use strict";

const TIERS = ["NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER"];
const MAX_ID = 2000000000;
const MAX_NAME = 31;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const compact = line.trim();
  if (compact.length === 0) {
    return [];
  }
  return compact.split(/\s+/);
}

function parseInteger(text) {
  if (!/^[+-]?\d+$/.test(text)) {
    throw new CommandError("ERR ARG");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -MAX_ID || value > MAX_ID) {
    throw new CommandError("ERR RANGE");
  }
  return value;
}

function parsePositive(text) {
  const value = parseInteger(text);
  if (value <= 0 || value > MAX_ID) {
    throw new CommandError("ERR ARG");
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value < low || value > high) {
    throw new CommandError("ERR RANGE");
  }
  return value;
}

function parseName(text) {
  if (!text || text.length > MAX_NAME) {
    throw new CommandError("ERR ARG");
  }
  return text;
}

function parseTier(text) {
  const upper = text.toUpperCase();
  if (upper === "ALL" || TIERS.includes(upper)) {
    return upper;
  }
  throw new CommandError("ERR ARG");
}

function tierName(index) {
  if (index < 0 || index >= TIERS.length) {
    return TIERS[0];
  }
  return TIERS[index];
}

module.exports = {
  TIERS,
  MAX_ID,
  MAX_NAME,
  CommandError,
  splitLine,
  parseInteger,
  parsePositive,
  parseBounded,
  parseName,
  parseTier,
  tierName,
};
