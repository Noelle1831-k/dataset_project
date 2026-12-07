"use strict";

function filterBySum(records, low, high) {
  return records.filter((record) => record.sum >= low && record.sum <= high);
}

function rankKey(record) {
  return [-record.score, -record.sum, record.id];
}

function sortRolls(records) {
  return records.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.sum !== right.sum) {
      return right.sum - left.sum;
    }
    return left.id - right.id;
  });
}

function leaderboard(records, k) {
  const ranked = sortRolls(records).slice(0, k);
  const lines = [];
  let position = 0;
  for (const record of ranked) {
    position += 1;
    lines.push(`RANK ${position} ID=${record.id} SCORE=${record.score} SUM=${record.sum}`);
  }
  return lines;
}

function scanExtremes(records) {
  let best = records[0].sum;
  let worst = records[0].sum;
  for (const record of records) {
    if (record.sum > best) {
      best = record.sum;
    }
    if (record.sum < worst) {
      worst = record.sum;
    }
  }
  return { best, worst };
}

module.exports = { filterBySum, rankKey, sortRolls, leaderboard, scanExtremes };
