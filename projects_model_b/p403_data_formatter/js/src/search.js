"use strict";

function filterRows(rows, column, low, high) {
  return rows.filter((row) => row[column] >= low && row[column] <= high)
    .map((row) => row.slice());
}

function dedupeRows(rows) {
  const seen = new Set();
  const kept = [];
  for (const row of rows) {
    const key = row.join(",");
    if (!seen.has(key)) {
      seen.add(key);
      kept.push(row.slice());
    }
  }
  return kept;
}

function compareRows(left, right, column) {
  if (left[column] !== right[column]) return left[column] - right[column];
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) return left[index] - right[index];
  }
  return 0;
}

function sortRows(rows, column) {
  return rows.map((row) => row.slice())
    .sort((left, right) => compareRows(left, right, column));
}

function reverseRows(rows) {
  return rows.map((row) => row.slice()).reverse();
}

function uniqueCount(rows) {
  return new Set(rows.map((row) => row.join(","))).size;
}

function tableValue(dataset, metric) {
  if (metric === "rows") return dataset.rows.length;
  if (metric === "unique") return uniqueCount(dataset.rows);
  let total = 0;
  for (const row of dataset.rows) {
    for (const value of row) total += value;
  }
  return total;
}

function rankTables(datasets, metric, top) {
  const scored = datasets.map((dataset) => [dataset.id, tableValue(dataset, metric)]);
  scored.sort((left, right) => {
    if (left[1] !== right[1]) return right[1] - left[1];
    if (left[0] < right[0]) return -1;
    if (left[0] > right[0]) return 1;
    return 0;
  });
  return scored.slice(0, top);
}

module.exports = {
  filterRows, dedupeRows, sortRows, reverseRows, uniqueCount, tableValue, rankTables,
};
