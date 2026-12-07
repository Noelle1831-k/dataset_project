"use strict";

const { rankedClips, scoreOf } = require("./ranking");

function medianScores(sortedValues) {
  const size = sortedValues.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return sortedValues[middle];
  }
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function buildStats(store) {
  const clips = Array.from(store.items.values());
  const scores = clips.map((item) => scoreOf(item)).sort((a, b) => a - b);
  let edited = 0;
  for (const item of clips) {
    if (item.edits > 0) {
      edited += 1;
    }
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  const count = scores.length;
  const average = count === 0 ? 0 : Math.floor(total / count);
  const leaders = rankedClips(store, 1);
  const topId = leaders.length === 0 ? "-" : leaders[0].id;
  return {
    count: count,
    edited: edited,
    sum: total,
    avg: average,
    median: medianScores(scores),
    min: count === 0 ? 0 : scores[0],
    max: count === 0 ? 0 : scores[count - 1],
    top: topId,
  };
}

function formatStats(stats) {
  return `STATS count=${stats.count} edited=${stats.edited} sum=${stats.sum} ` +
    `avg=${stats.avg} median=${stats.median} min=${stats.min} ` +
    `max=${stats.max} top=${stats.top}`;
}

module.exports = { medianScores, buildStats, formatStats };
