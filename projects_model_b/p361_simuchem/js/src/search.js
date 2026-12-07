"use strict";

// Predicate filtering, multi-key ranking and leaderboard scans.

function compareReactions(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.lastYield !== right.lastYield) {
    return right.lastYield - left.lastYield;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function rankAll(reactions) {
  return reactions.slice().sort(compareReactions);
}

function topK(reactions, k) {
  const ranked = rankAll(reactions);
  const limit = Math.min(Math.max(k, 0), ranked.length);
  const result = [];
  for (let index = 0; index < limit; index += 1) {
    result.push({ position: index + 1, item: ranked[index] });
  }
  return result;
}

function filterRange(reactions, low, high) {
  if (low > high) {
    return [];
  }
  const selected = reactions.filter((item) => item.score >= low && item.score <= high);
  return rankAll(selected);
}

function countAtLeast(reactions, threshold) {
  let total = 0;
  for (const item of reactions) {
    if (item.score >= threshold) {
      total += 1;
    }
  }
  return total;
}

module.exports = { compareReactions, rankAll, topK, filterRange, countAtLeast };
