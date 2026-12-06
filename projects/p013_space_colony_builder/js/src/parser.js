"use strict";

const TYPE_NAMES = ["HAB", "MINE", "SOLAR", "FARM", "LAB"];
const PLANET_NAMES = ["TERRA", "MARS", "EUROPA"];

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function normalizeWord(text) {
  return text.toUpperCase();
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(body);
  if (!Number.isSafeInteger(value) || value > 1000000000 || value < -1000000000) {
    return null;
  }
  return (text[0] === "-" ? -value : value);
}

function typeIndex(name) {
  const upper = normalizeWord(name);
  for (let index = 0; index < TYPE_NAMES.length; index += 1) {
    if (upper === TYPE_NAMES[index]) {
      return index;
    }
  }
  return -1;
}

function isPlanet(name) {
  return PLANET_NAMES.includes(normalizeWord(name));
}

function commandName(tokens) {
  return tokens.length === 0 ? "" : normalizeWord(tokens[0]);
}

module.exports = {
  TYPE_NAMES, PLANET_NAMES, tokenize, normalizeWord, parseInteger,
  typeIndex, isPlanet, commandName
};
