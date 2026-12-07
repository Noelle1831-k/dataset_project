"use strict";
// Exact integer scoring and canonical report formatters.
const SOLVED_BONUS = 1000;
const DIFFICULTY_BONUS = { EASY: 300, MEDIUM: 500, HARD: 800 };

function progressPercent(filled) {
  return Math.floor((filled * 100) / 81);
}

function calculateScore(filled, difficulty, moves, hints, undos, solved) {
  let raw = filled * 10 + DIFFICULTY_BONUS[difficulty];
  if (solved) raw += SOLVED_BONUS;
  raw -= moves * 2 + hints * 15 + undos * 5;
  return Math.max(0, raw);
}

function formatCheck(status, filled, errors, candidates, score) {
  return `CHECK status=${status} filled=${filled} errors=${errors} candidates=${candidates} score=${score}`;
}

function formatStats(difficulty, filled, errors, candidates, moves, hints, undos, score, solved) {
  return `STATS difficulty=${difficulty.toLowerCase()} filled=${filled} empty=${81 - filled} ` +
    `errors=${errors} candidates=${candidates} moves=${moves} hints=${hints} undos=${undos} ` +
    `progress=${progressPercent(filled)} score=${score} solved=${solved ? 1 : 0}`;
}

function evaluateMetrics(filled, difficulty, counters, solved) {
  const score = calculateScore(filled, difficulty, counters.moves, counters.hints, counters.undos, solved);
  return { progress: progressPercent(filled), score, solved };
}

module.exports = { progressPercent, calculateScore, formatCheck, formatStats, evaluateMetrics };
