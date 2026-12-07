"use strict";

const MAX_CITY_LEN = 12;
const ID_LO = 1;
const ID_HI = 999999;
const FIELDS = ["distance", "minutes", "cost", "traffic"];
const LIMITS = {
  distance: [1, 10000],
  minutes: [1, 100000],
  cost: [0, 10000000],
  traffic: [0, 100],
};

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseRange(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validCity(token) {
  return typeof token === "string" && /^[A-Za-z0-9]{1,12}$/.test(token);
}

function isMode(mode) {
  return mode === "short" || mode === "cheap" || mode === "calm";
}

function routeArgs(tokens) {
  if (tokens.length !== 8) {
    return null;
  }
  const rid = parseRange(tokens[1], ID_LO, ID_HI);
  if (rid === null || !validCity(tokens[2]) || !validCity(tokens[3])) {
    return null;
  }
  const values = [];
  for (let i = 0; i < FIELDS.length; i += 1) {
    const field = FIELDS[i];
    const pair = LIMITS[field];
    const value = parseRange(tokens[4 + i], pair[0], pair[1]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return {
    rid,
    origin: tokens[2],
    dest: tokens[3],
    distance: values[0],
    minutes: values[1],
    cost: values[2],
    traffic: values[3],
  };
}

module.exports = {
  MAX_CITY_LEN,
  ID_LO,
  ID_HI,
  FIELDS,
  LIMITS,
  splitLine,
  parseInteger,
  parseRange,
  validCity,
  isMode,
  routeArgs,
};
