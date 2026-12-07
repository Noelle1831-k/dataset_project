"use strict";

function compareDesc(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return left.id - right.id;
}

function scanRange(store, sport, lo, hi) {
  const hits = [];
  for (const rec of store.bySport(sport)) {
    if (rec.score >= lo && rec.score <= hi) {
      hits.push(rec);
    }
  }
  hits.sort(compareDesc);
  return hits;
}

function formatListing(hits) {
  const lines = ["COUNT " + hits.length];
  for (const rec of hits) {
    lines.push("REC " + rec.id + " " + rec.athlete + " " + rec.sport + " " + rec.score + " " + rec.frames);
  }
  return lines;
}

function collectScores(records) {
  const scores = [];
  for (const rec of records) {
    scores.push(rec.score);
  }
  return scores;
}

module.exports = { compareDesc, scanRange, formatListing, collectScores };
