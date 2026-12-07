"use strict";

const CLASSES = ["local", "arterial", "highway", "express"];
const FREE_SPEED = { local: 40, arterial: 55, highway: 90, express: 110 };
const BASE_RISK = { local: 3000, arterial: 3600, highway: 3200, express: 2800 };
const MAX_ID = 1000000;
const MAX_SEGMENTS = 256;
const MAX_LANES = 8;
const MAX_HOUR = 23;
const MAX_NAME = 31;
const MAX_OBS_PER_SEG = 24;
const MAX_HISTORY = 256;
const INT_LIMIT = 1000000000;
const ARITY = { ADD: 5, OBS: 5, DEL: 1, PREDICT: 2, RANK: 1, QUERY: 3, STATS: 1, UNDO: 0 };

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function isBlank(line) {
  return line.trim().length === 0;
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    index = 1;
  } else if (token[0] === "+") {
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  let value = 0;
  while (index < token.length) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function inRange(value, low, high) {
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return { value: null, err: "ERR TYPE" };
  }
  if (!inRange(value, low, high)) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value, err: null };
}

function validName(token) {
  if (token === undefined || token.length === 0 || token.length > MAX_NAME) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function parseClass(token) {
  for (let i = 0; i < CLASSES.length; i += 1) {
    if (CLASSES[i] === token) {
      return token;
    }
  }
  return null;
}

function knownCommand(word) {
  return Object.prototype.hasOwnProperty.call(ARITY, word);
}

function checkArity(word, tokens) {
  if (!knownCommand(word)) {
    return false;
  }
  return tokens.length - 1 === ARITY[word];
}

module.exports = {
  CLASSES, FREE_SPEED, BASE_RISK, MAX_ID, MAX_SEGMENTS, MAX_LANES, MAX_HOUR,
  MAX_NAME, MAX_OBS_PER_SEG, MAX_HISTORY, ARITY,
  splitLine, isBlank, parseInteger, inRange, parseBounded, validName, parseClass,
  knownCommand, checkArity,
};
