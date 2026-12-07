"use strict";

function rankRecords(records) {
  return records.slice().sort((left, right) => {
    if (left[7] !== right[7]) {
      return right[7] - left[7];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    if (left[0] > right[0]) {
      return 1;
    }
    return 0;
  });
}

function runTop(store, limit, kind) {
  let records = store.allRecords();
  if (kind.length > 0) {
    records = records.filter((record) => record[2] === kind);
  }
  records = rankRecords(records);
  const shown = Math.min(limit, records.length);
  const lines = ["TOP " + shown];
  for (let i = 0; i < shown; i += 1) {
    lines.push("R " + (i + 1) + " " + records[i][0] + " " + records[i][7]);
  }
  return lines;
}

function histogram(records, field) {
  const counts = new Map();
  for (const record of records) {
    const key = field === "kind" ? record[2] : record[3];
    counts.set(key, (counts.get(key) || 0) + 1);
  }
  return Array.from(counts.entries()).sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] < right[0] ? -1 : 1;
  });
}

function runHist(store, field) {
  const ordered = histogram(store.allRecords(), field);
  const lines = ["HIST " + ordered.length];
  for (const pair of ordered) {
    lines.push("B " + pair[0] + " " + pair[1]);
  }
  return lines;
}

module.exports = { rankRecords, runTop, histogram, runHist };
