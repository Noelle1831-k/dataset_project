"use strict";

const MAX_ID_LEN = 16;
const MAX_NAME_LEN = 24;
const MAX_SEED = 1000000000;
const MAX_UNDO = 50;
const MAX_LIMIT = 10;

function splitLine(line) {
  return line.trim().split(/\s+/);
}

function isName(text) {
  if (!text || text.length > MAX_NAME_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!(digit || upper || lower || ch === "_")) {
      return false;
    }
  }
  return true;
}

function parseId(text) {
  if (!text || text.length > MAX_ID_LEN) {
    return null;
  }
  return isName(text) ? text : null;
}

function parseStrictInt(text, low, high) {
  if (text === null || text === undefined || text === "") {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === 1 && text.length === 1) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    if (text[i] < "0" || text[i] > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseLine(line) {
  const parts = splitLine(line);
  if (parts.length === 0) {
    return null;
  }
  const command = parts[0].toUpperCase();
  const params = {};
  for (let i = 1; i < parts.length; i += 1) {
    const item = parts[i];
    const eq = item.indexOf("=");
    if (eq <= 0 || eq === item.length - 1) {
      return null;
    }
    params[item.slice(0, eq).toLowerCase()] = item.slice(eq + 1);
  }
  return { command, params };
}

function requireKeys(params, keys) {
  for (let i = 0; i < keys.length; i += 1) {
    if (!(keys[i] in params)) {
      return false;
    }
  }
  return true;
}

function onlyKeys(params, allowed) {
  const keys = Object.keys(params);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_SEED, MAX_UNDO, MAX_LIMIT,
  splitLine, isName, parseId, parseStrictInt,
  parseLine, requireKeys, onlyKeys,
};
