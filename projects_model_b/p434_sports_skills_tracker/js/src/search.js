"use strict";

const { masteryBp, renderBoard, renderFilter } = require("./metrics");

function compareId(left, right) {
  if (left.sid < right.sid) return -1;
  if (left.sid > right.sid) return 1;
  return 0;
}

function filterRecords(records, criteria) {
  const selected = records.filter((record) => {
    if (criteria.sport !== undefined && record.sport !== criteria.sport) return false;
    if (criteria.level !== undefined && record.level !== criteria.level) return false;
    if (criteria.minimum !== undefined && masteryBp(record) < criteria.minimum) return false;
    return true;
  });
  if (criteria.order === "id") {
    selected.sort(compareId);
  } else if (criteria.order === "reps") {
    selected.sort((left, right) => (right.reps - left.reps) || compareId(left, right));
  } else {
    selected.sort((left, right) => (masteryBp(right) - masteryBp(left)) || compareId(left, right));
  }
  return selected;
}

function leaderboardRecords(records, limit) {
  const ordered = records.slice().sort((left, right) => (
    (masteryBp(right) - masteryBp(left)) ||
    (right.best - left.best) ||
    (right.reps - left.reps) ||
    compareId(left, right)
  ));
  return ordered.slice(0, limit);
}

function renderFiltered(records, criteria) {
  return renderFilter(filterRecords(records, criteria));
}

function renderLeaderboard(records, limit) {
  return renderBoard(leaderboardRecords(records, limit));
}

module.exports = { filterRecords, leaderboardRecords, renderFiltered, renderLeaderboard };
