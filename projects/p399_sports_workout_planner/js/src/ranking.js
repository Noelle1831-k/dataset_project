"use strict";

function baseScore(record) {
  const setsCount = record.sets;
  const reps = record.reps;
  const load = record.load;
  const duration = record.duration;
  let value = 0;
  if (record.type === "STRENGTH") {
    value = setsCount * reps * (load + 10) + duration * 15;
  } else if (record.type === "CARDIO") {
    value = reps * (duration + load + 5) + setsCount * 20;
  } else {
    value = setsCount * (duration + reps + 20) + load * 2;
  }
  return value;
}

function recordScore(record) {
  return baseScore(record) + record.sessions * 100;
}

function compareRank(left, right) {
  const leftScore = recordScore(left);
  const rightScore = recordScore(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.duration !== right.duration) {
    return right.duration - left.duration;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function orderedRecords(records) {
  return records.slice().sort(compareRank);
}

function topRecords(state, limit) {
  const ordered = orderedRecords(state.exercises);
  const count = Math.min(limit, ordered.length);
  return ordered.slice(0, count);
}

function bestRecord(state) {
  const ordered = orderedRecords(state.exercises);
  if (ordered.length === 0) {
    return null;
  }
  return ordered[0];
}

module.exports = {
  baseScore, recordScore, compareRank, orderedRecords,
  topRecords, bestRecord,
};
