"use strict";

const { latestRecord } = require("./domain");
const { averageMetric, formatRank } = require("./metrics");

function compareUid(left, right) {
  if (left.uid < right.uid) {
    return -1;
  }
  return left.uid > right.uid ? 1 : 0;
}

function latestPairs(registry, metric) {
  const found = [];
  for (const user of registry.allUsers()) {
    const record = latestRecord(user, metric);
    if (record !== undefined) {
      found.push({ value: record.value, user });
    }
  }
  return found;
}

function filterRows(registry, metric, low, high, order) {
  const matches = latestPairs(registry, metric).filter(
    (pair) => pair.value >= low && pair.value <= high
  );
  if (matches.length === 0) {
    return ["EMPTY FILTER"];
  }
  matches.sort((left, right) => {
    const valueOrder = order === "desc"
      ? right.value - left.value
      : left.value - right.value;
    return valueOrder !== 0 ? valueOrder : compareUid(left.user, right.user);
  });
  return matches.map((pair) =>
    "FILTER id=" + pair.user.uid + " name=" + pair.user.name +
    " metric=" + metric + " value=" + pair.value
  );
}

function leaderboardRows(registry, metric, top) {
  const scored = [];
  for (const user of registry.allUsers()) {
    if (user.records.some((record) => record.metric === metric)) {
      scored.push({ average: averageMetric(user, metric), user });
    }
  }
  if (scored.length === 0) {
    return ["EMPTY LEADERBOARD"];
  }
  scored.sort((left, right) => {
    if (right.average !== left.average) {
      return right.average - left.average;
    }
    return compareUid(left.user, right.user);
  });
  const lines = [];
  for (let index = 0; index < scored.length && index < top; index += 1) {
    const entry = scored[index];
    lines.push(formatRank(index + 1, entry.user, metric, entry.average));
  }
  return lines;
}

module.exports = { compareUid, latestPairs, filterRows, leaderboardRows };
