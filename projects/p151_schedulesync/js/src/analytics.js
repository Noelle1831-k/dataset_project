"use strict";

const { selectTasks } = require("./query");

function mergedBusy(rows, begin, end) {
  const spans = [];
  for (const task of rows) {
    const left = Math.max(begin, task.start);
    const right = Math.min(end, task.finish());
    if (left < right) {
      spans.push([left, right]);
    }
  }
  spans.sort((a, b) => (a[0] - b[0]) || (a[1] - b[1]));
  let total = 0;
  let cursor = 0;
  let index = 0;
  while (index < spans.length) {
    const left = spans[index][0];
    const right = spans[index][1];
    if (index === 0 || left > cursor) {
      total += right - left;
      cursor = right;
    } else if (right > cursor) {
      total += right - cursor;
      cursor = right;
    }
    index += 1;
  }
  return total;
}

function conflictPairs(rows, begin, end) {
  let pairs = 0;
  for (let first = 0; first < rows.length; first += 1) {
    for (let second = first + 1; second < rows.length; second += 1) {
      const a = rows[first];
      const b = rows[second];
      const left = Math.max(begin, a.start, b.start);
      const right = Math.min(end, a.finish(), b.finish());
      if (left < right) {
        pairs += 1;
      }
    }
  }
  return pairs;
}

function report(store, begin, end) {
  const rows = selectTasks(store, begin, end, null);
  const count = rows.length;
  const width = end - begin;
  const busy = mergedBusy(rows, begin, end);
  const util = width > 0 ? Math.floor((busy * 10000) / width) : 0;
  const conflicts = conflictPairs(rows, begin, end);
  const durations = rows.map((task) => task.duration).sort((a, b) => a - b);
  let average = 0;
  let median = 0;
  if (count > 0) {
    let sum = 0;
    for (const value of durations) {
      sum += value;
    }
    average = Math.floor(sum / count);
    median = durations[Math.floor((count - 1) / 2)];
  }
  return "REPORT " + count + " " + busy + " " + util + " " + conflicts +
    " " + average + " " + median;
}

module.exports = { mergedBusy, conflictPairs, report };
