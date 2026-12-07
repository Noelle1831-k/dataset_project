"use strict";

const CONDITIONS = new Set(["CARDIAC", "ORTHO", "NEURO", "PULMONARY", "METABOLIC"]);

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0 || text[0] === "+") {
    return null;
  }
  if (!/^-?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validWord(text, maximum = 32) {
  if (typeof text !== "string" || text.length === 0 || text.length > maximum) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function validCondition(text) {
  return CONDITIONS.has(text);
}

function parseExercise(tokens) {
  if (tokens.length !== 7) {
    return null;
  }
  const id = parseInteger(tokens[1], 1, 1000000);
  if (id === null || !validWord(tokens[2]) || !validCondition(tokens[3])) {
    return null;
  }
  const difficulty = parseInteger(tokens[4], 1, 5);
  const targetReps = parseInteger(tokens[5], 1, 500);
  const targetMinutes = parseInteger(tokens[6], 1, 120);
  if (difficulty === null || targetReps === null || targetMinutes === null) {
    return null;
  }
  return {
    id,
    name: tokens[2],
    condition: tokens[3],
    difficulty,
    targetReps,
    targetMinutes,
  };
}

module.exports = {
  CONDITIONS,
  tokenize,
  parseInteger,
  validWord,
  validCondition,
  parseExercise,
};
