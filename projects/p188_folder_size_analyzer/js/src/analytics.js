"use strict";

function summarize(state) {
  const sizes = state.folders.map((folder) => folder.size);
  const count = sizes.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0, 0];
  }
  let total = 0;
  for (const value of sizes) {
    total += value;
  }
  const mean = Math.floor(total / count);
  const ordered = sizes.slice().sort((left, right) => left - right);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[(count - 1) / 2];
  } else {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  const largest = ordered[count - 1];
  const smallest = ordered[0];
  let outliers = 0;
  for (const value of sizes) {
    if (value > mean * 2) {
      outliers += 1;
    }
  }
  return [count, total, mean, median, largest, smallest, outliers];
}

function formatAgg(state) {
  const parts = summarize(state);
  return ["OK " + parts.join(" ")];
}

module.exports = { summarize, formatAgg };
