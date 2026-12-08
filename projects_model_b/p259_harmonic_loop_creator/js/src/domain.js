"use strict";
/** Domain vocabulary, entity factories, and integer score components. */
const QUALITIES = ["maj", "min", "dim", "aug", "sus"];
const QUALITY_BONUS = { maj: 8, min: 6, dim: 3, aug: 4, sus: 5 };
const STABLE = "stable";
const DENSE = "dense";

function createLoop(loopId, tempo, key) {
  return { id: loopId, tempo, key, chords: {} };
}

function createChord(degree, quality, beats) {
  return { degree, quality, beats };
}

function chordPoints(chord) {
  return chord.beats * 10 + QUALITY_BONUS[chord.quality] + (chord.degree % 3);
}

function loopScore(loop) {
  let total = 0;
  for (const chord of Object.values(loop.chords)) {
    total += chordPoints(chord);
  }
  return total + Math.floor(loop.tempo / 10) + loop.key;
}

function qualityCounts(loop) {
  const counts = {};
  for (const quality of QUALITIES) {
    counts[quality] = 0;
  }
  for (const chord of Object.values(loop.chords)) {
    counts[chord.quality] += 1;
  }
  return counts;
}

function isDense(loop) {
  let beats = 0;
  let augmented = 0;
  for (const chord of Object.values(loop.chords)) {
    beats += chord.beats;
    if (chord.quality === "aug") {
      augmented += 1;
    }
  }
  return beats > 32 || augmented > 1;
}

function eventLine(loopId, slot, chord) {
  return `EVENT ${loopId} ${slot} degree=${chord.degree} quality=${chord.quality} beats=${chord.beats}`;
}

module.exports = { QUALITIES, QUALITY_BONUS, STABLE, DENSE, createLoop, createChord,
  chordPoints, loopScore, qualityCounts, isDense, eventLine };
