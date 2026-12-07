"use strict";

const { coveringSpan } = require("./query");

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(store) {
  const events = store.allEvents();
  if (events.length === 0) {
    return [0, 0, 0, 0, 0];
  }
  let totalDuration = 0;
  let totalScore = 0;
  const scores = [];
  for (const event of events) {
    totalDuration += event.duration();
    totalScore += event.score;
    scores.push(event.score);
  }
  const count = events.length;
  const coverage = coveringSpan(events);
  const mean = Math.floor(totalScore / count);
  const median = medianScore(scores);
  return [count, totalDuration, coverage, mean, median];
}

module.exports = { medianScore, summarize };
