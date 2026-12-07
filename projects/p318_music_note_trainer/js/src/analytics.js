"use strict";

const ranking = require("./ranking");

function formatRankRow(item) {
  return `${item.id} ${item.attempts} ${item.correct} ${ranking.accuracyBp(item)} ${item.difficulty}`;
}

function totals(store) {
  let exercises = 0;
  let attempts = 0;
  let correct = 0;
  let difficultySum = 0;
  for (const item of store.values()) {
    exercises += 1;
    attempts += item.attempts;
    correct += item.correct;
    difficultySum += item.difficulty;
  }
  return { exercises, attempts, correct, difficultySum };
}

function statsLine(store) {
  const data = totals(store);
  let accuracy = 0;
  if (data.attempts > 0) {
    accuracy = Math.floor(data.correct * 10000 / data.attempts);
  }
  let avgDifficulty = 0;
  if (data.exercises > 0) {
    avgDifficulty = Math.floor(data.difficultySum * 100 / data.exercises);
  }
  return `STATS exercises=${data.exercises} attempts=${data.attempts} correct=${data.correct} accuracy_bp=${accuracy} avg_diff_cx=${avgDifficulty}`;
}

module.exports = { formatRankRow, totals, statsLine };
