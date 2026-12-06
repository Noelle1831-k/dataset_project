"use strict";

const METRICS = ["lines", "tags", "score"];

function metricValue(snippet, by) {
  if (by === "lines") {
    return snippet.lineCount();
  }
  if (by === "tags") {
    return snippet.tagCount();
  }
  return snippet.score();
}

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankRows(store, k, by) {
  const cand = [];
  for (const id of store.ids()) {
    const snippet = store.get(id);
    if (snippet === null) {
      continue;
    }
    cand.push({ value: metricValue(snippet, by), id: id });
  }
  cand.sort((left, right) => (right.value - left.value) || compareId(left.id, right.id));
  const rows = [];
  let pos = 1;
  for (const item of cand.slice(0, k)) {
    rows.push([pos, item.id, item.value]);
    pos += 1;
  }
  return rows;
}

function leaderboardPositions(store, by) {
  const table = {};
  for (const row of rankRows(store, store.count(), by)) {
    table[row[1]] = row[0];
  }
  return table;
}

module.exports = {
  METRICS: METRICS,
  metricValue: metricValue,
  rankRows: rankRows,
  leaderboardPositions: leaderboardPositions,
};
