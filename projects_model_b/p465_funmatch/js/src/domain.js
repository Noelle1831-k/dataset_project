"use strict";

const { protocolError } = require("./lexer");

const THEMES = ["animals", "sports", "emojis"];
const DIFFICULTIES = ["easy", "normal", "hard"];
const TARGETS = { easy: 6, normal: 10, hard: 15 };
const MULTIPLIERS = { easy: 1, normal: 2, hard: 3 };

function validateName(raw) {
  const value = raw.trim().toLowerCase();
  if (value.length < 1 || value.length > 24) {
    throw protocolError("NAME");
  }
  for (const char of value) {
    const valid = (char >= "a" && char <= "z") ||
      (char >= "0" && char <= "9") || char === "_" || char === "-";
    if (!valid) {
      throw protocolError("NAME");
    }
  }
  return value;
}

function validateTheme(raw) {
  const value = raw.toLowerCase();
  if (!THEMES.includes(value)) {
    throw protocolError("THEME");
  }
  return value;
}

function validateDifficulty(raw) {
  const value = raw.toLowerCase();
  if (!DIFFICULTIES.includes(value)) {
    throw protocolError("DIFFICULTY");
  }
  return value;
}

function createPlayer(name, theme, difficulty) {
  return {
    name,
    theme,
    difficulty,
    bestScore: 0,
    lastScore: 0,
    games: 0,
    completedGames: 0,
    totalMoves: 0,
    totalMatches: 0,
    totalTimeMs: 0,
  };
}

function scoreGame(moves, matches, timeMs, difficulty) {
  const target = TARGETS[difficulty];
  let base = matches * 100;
  if (matches === target) {
    base += 400;
  }
  const penalty = Math.max(0, moves - matches) * 6 + Math.floor(timeMs / 1000) * 2;
  const score = (base - penalty) * MULTIPLIERS[difficulty];
  return Math.max(0, score);
}

function validateGame(player, moves, matches, timeMs) {
  if (moves < 1 || moves > 1000) {
    throw protocolError("MOVES");
  }
  if (matches < 0 || matches > TARGETS[player.difficulty]) {
    throw protocolError("MATCHES");
  }
  if (timeMs < 1 || timeMs > 3600000) {
    throw protocolError("TIME");
  }
  return true;
}

module.exports = {
  DIFFICULTIES,
  MULTIPLIERS,
  TARGETS,
  THEMES,
  createPlayer,
  scoreGame,
  validateDifficulty,
  validateGame,
  validateName,
  validateTheme,
};
