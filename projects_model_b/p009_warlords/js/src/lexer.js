"use strict";
// Strict token decoding and scalar bounds for the Warlords protocol.
const TERRAINS = Object.freeze(["PLAINS", "FOREST", "HILLS", "DESERT", "COAST"]);
const MAX_ID = 9999;
const MAX_GOLD = 99999;
const MAX_TROOPS = 1000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function validName(token) {
  return typeof token === "string" && /^[A-Za-z0-9_]{1,12}$/.test(token);
}

function parseTerrain(token) {
  return TERRAINS.includes(token) ? token : null;
}

function parseId(token) {
  const value = parseInteger(token);
  return inRange(value, 1, MAX_ID) ? value : null;
}

module.exports = {
  TERRAINS, MAX_ID, MAX_GOLD, MAX_TROOPS,
  tokenize, parseInteger, inRange, validName, parseTerrain, parseId,
};
