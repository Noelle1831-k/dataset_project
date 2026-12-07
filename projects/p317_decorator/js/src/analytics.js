"use strict";

function statsSummary(records, assetCount) {
  const count = records.length;
  let total = 0;
  let largest = 0;
  let smallest = 0;
  const colors = new Set();
  for (const record of records) {
    total += record[7];
    colors.add(record[3]);
  }
  let mean = 0;
  let median = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    const areas = records.map((record) => record[7]).sort((a, b) => a - b);
    median = areas[Math.floor((count - 1) / 2)];
    smallest = areas[0];
    largest = areas[areas.length - 1];
  }
  return [count, assetCount, total, mean, median, smallest, largest, colors.size];
}

function runStats(store) {
  const records = store.allRecords();
  const values = statsSummary(records, store.assets.size);
  return ["STATS " + values.join(" ")];
}

module.exports = { statsSummary, runStats };
