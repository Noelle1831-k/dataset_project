"use strict";

const { topNotes } = require("./search");

function medianScore(ordered) {
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(ordered) {
  if (ordered.length === 0) {
    return 0;
  }
  const index = Math.floor(((ordered.length - 1) * 90) / 100);
  return ordered[index];
}

function evaluateMetrics(notes) {
  const scores = notes.map((note) => note.score).sort((left, right) => left - right);
  const count = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const average = count === 0 ? 0 : Math.floor(total / count);
  return {
    count,
    avg: average,
    median: medianScore(scores),
    p90: percentile90(scores),
  };
}

function renderReport(notes, limit) {
  const summary = evaluateMetrics(notes);
  const lines = [
    `STATS count=${summary.count} avg=${summary.avg} median=${summary.median} p90=${summary.p90}`,
  ];
  for (const note of topNotes(notes, limit)) {
    lines.push(`TOP ${note.noteId} ${note.score} ${note.tag}`);
  }
  return lines;
}

module.exports = { medianScore, percentile90, evaluateMetrics, renderReport };
