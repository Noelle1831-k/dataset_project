"use strict";

function medianScore(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function statsReport(vault) {
  const entries = vault.allEntries();
  if (entries.length === 0) {
    return "STATS 0 0 0 0 0 0 0 0";
  }
  const scores = entries.map((entry) => entry.score);
  const total = scores.length;
  let scoreSum = 0;
  let weak = 0;
  const secretCounts = {};
  for (let i = 0; i < entries.length; i += 1) {
    scoreSum += scores[i];
    if (scores[i] < 50) {
      weak += 1;
    }
    const key = entries[i].fingerprint;
    secretCounts[key] = (secretCounts[key] || 0) + 1;
  }
  const average = Math.floor(scoreSum / total);
  const maximum = Math.max.apply(null, scores);
  const minimum = Math.min.apply(null, scores);
  let reused = 0;
  let unique = 0;
  for (let i = 0; i < entries.length; i += 1) {
    if (secretCounts[entries[i].fingerprint] > 1) {
      reused += 1;
    }
  }
  unique = Object.keys(secretCounts).length;
  const median = medianScore(scores);
  return `STATS ${total} ${average} ${median} ${maximum} ${minimum} ${weak} ${reused} ${unique}`;
}

module.exports = { medianScore, statsReport };
