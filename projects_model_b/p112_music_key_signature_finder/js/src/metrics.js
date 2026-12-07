"use strict";

const { PITCH_NAMES, scaleFor, signatureIndex } = require("./domain");

function keyToken(tonic, mode) {
  return PITCH_NAMES[((tonic % 12) + 12) % 12] + ":" + mode;
}

function scoreCandidate(notes, tonic, mode) {
  const counts = new Array(12).fill(0);
  for (const pc of notes) counts[pc] += 1;
  const intervals = scaleFor(mode);
  const third = mode === "major" ? 4 : 3;
  const weights = new Array(12).fill(-4);
  for (const degree of intervals) weights[(tonic + degree) % 12] = 2;
  weights[tonic] = 6;
  weights[(tonic + third) % 12] = 4;
  weights[(tonic + 7) % 12] = 5;
  let raw = 0;
  for (let pc = 0; pc < 12; pc += 1) raw += counts[pc] * weights[pc];
  let uniqueDegrees = 0;
  for (const degree of intervals) {
    if (counts[(tonic + degree) % 12] > 0) uniqueDegrees += 1;
  }
  const finalBonus = notes[notes.length - 1] === tonic ? 3 : 0;
  const score = raw + uniqueDegrees * 2 + finalBonus;
  const denominator = 6 * notes.length + 17;
  const confidence = score <= 0 ? 0 : Math.min(10000, Math.floor((score * 10000) / denominator));
  return {
    tonic, mode, score, confidence, signature: signatureIndex(tonic, mode),
    tonicHits: counts[tonic], uniqueDegrees,
  };
}

function better(candidate, incumbent) {
  if (incumbent === null) return true;
  if (candidate.score !== incumbent.score) return candidate.score > incumbent.score;
  const leftComplexity = Math.abs(candidate.signature);
  const rightComplexity = Math.abs(incumbent.signature);
  if (leftComplexity !== rightComplexity) return leftComplexity < rightComplexity;
  const leftMode = candidate.mode === "major" ? 0 : 1;
  const rightMode = incumbent.mode === "major" ? 0 : 1;
  if (leftMode !== rightMode) return leftMode < rightMode;
  return candidate.tonic < incumbent.tonic;
}

function inferKey(notes) {
  let best = null;
  for (let tonic = 0; tonic < 12; tonic += 1) {
    for (const mode of ["major", "minor"]) {
      const candidate = scoreCandidate(notes, tonic, mode);
      if (better(candidate, best)) best = candidate;
    }
  }
  return best;
}

function median(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  let index = Math.floor((percent * ordered.length + 99) / 100) - 1;
  index = Math.max(0, Math.min(ordered.length - 1, index));
  return ordered[index];
}

function rollup(tracks) {
  const values = tracks.map((track) => track.confidence);
  if (!values.length) return { avg: 0, median: 0, p90: 0, outliers: 0 };
  let total = 0;
  for (const value of values) total += value;
  const average = Math.floor(total / values.length);
  let outliers = 0;
  values.forEach((value) => {
    if (value > average + 2500 || value < average - 2500) outliers += 1;
  });
  return { avg: average, median: median(values), p90: percentile(values, 90), outliers };
}

module.exports = { keyToken, inferKey, median, percentile, rollup };
