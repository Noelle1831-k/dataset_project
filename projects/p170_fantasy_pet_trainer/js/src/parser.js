"use strict";

const SPECIES = ["dragon", "unicorn", "phoenix"];
const SKILLS = ["fly", "race", "battle"];
const MODES = ["fly", "race", "battle"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseId(token) {
  if (token === undefined || token.length < 1 || token.length > 16) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (!isAlpha(ch) && !isDigit(ch) && ch !== "_") {
      return null;
    }
  }
  return token;
}

function parseInteger(token, low, high) {
  if (token === undefined || token === "") {
    return null;
  }
  let start = 0;
  if (token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    if (!isDigit(token[i])) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseSpecies(token, allowAll) {
  if (allowAll && token === "all") {
    return "all";
  }
  for (const name of SPECIES) {
    if (token === name) {
      return name;
    }
  }
  return null;
}

function parseSkill(token) {
  for (const name of SKILLS) {
    if (token === name) {
      return name;
    }
  }
  return null;
}

function commandName(token) {
  if (token === undefined) {
    return null;
  }
  return token.toUpperCase();
}

module.exports = {
  SPECIES, SKILLS, MODES, tokenize, parseId, parseInteger,
  parseSpecies, parseSkill, commandName,
};
