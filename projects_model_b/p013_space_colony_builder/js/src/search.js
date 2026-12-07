"use strict";
// Predicate filtering and deterministic leaderboard ordering.

const { colonyScore } = require("./domain");

function compareColonies(left, right) {
  const leftScore = colonyScore(left);
  const rightScore = colonyScore(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankColonies(colonies) {
  return colonies.slice().sort(compareColonies);
}

function topColonies(colonies, limit = 5) {
  if (limit <= 0) {
    return [];
  }
  const ranked = rankColonies(colonies);
  const selected = [];
  for (const colony of ranked) {
    if (selected.length >= limit) {
      break;
    }
    selected.push(colony);
  }
  return selected;
}

function findByScore(colonies, minimum) {
  return colonies.filter((colony) => colonyScore(colony) >= minimum);
}

module.exports = { compareColonies, rankColonies, topColonies, findByScore };
