"use strict";

function passesFilter(row, minimum, maximum) {
  // Inclusive score range check.
  return row.score >= minimum && row.score <= maximum;
}

function rankKey(row) {
  // Higher score, then fewer ticks, then level id and stable run order.
  return [-row.score, row.ticks, row.id, row.run];
}

function compareRank(left, right) {
  const a = rankKey(left);
  const b = rankKey(right);
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] < b[i]) {
      return -1;
    }
    if (a[i] > b[i]) {
      return 1;
    }
  }
  return 0;
}

function filterAndRank(records, top, minimum, maximum) {
  // Scan the record set, apply the inclusive range, and slice the best entries.
  const min = minimum === undefined ? 0 : minimum;
  const max = maximum === undefined ? 1000000 : maximum;
  const matched = records.filter((row) => passesFilter(row, min, max));
  matched.sort(compareRank);
  return matched.slice(0, top);
}

function scanLevels(levels, minimumStars) {
  // Return qualifying level ids in canonical lexical order.
  const found = [];
  for (const [levelId, level] of levels) {
    if (level.stars.size >= minimumStars) {
      found.push(levelId);
    }
  }
  return found.sort();
}

module.exports = { passesFilter, rankKey, compareRank, filterAndRank, scanLevels };
