"use strict";
/** Predicate scans and top-K ranking over repository snapshots. */
const { eventLine, loopScore } = require("./domain");

function filterEvents(registry, quality, minBeats, maxBeats) {
  const lines = [];
  for (const loop of registry.allLoops()) {
    const slots = Object.keys(loop.chords).map(Number).sort((a, b) => a - b);
    for (const slot of slots) {
      const chord = loop.chords[slot];
      if (chord.quality === quality && chord.beats >= minBeats && chord.beats <= maxBeats) {
        lines.push(eventLine(loop.id, slot, chord));
      }
    }
  }
  return lines.length > 0 ? lines : ["NONE"];
}

function leaderboard(registry, limit) {
  const eligible = registry.allLoops().filter((loop) => Object.keys(loop.chords).length > 0);
  eligible.sort((left, right) => {
    const difference = loopScore(right) - loopScore(left);
    if (difference !== 0) {
      return difference;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  const lines = [];
  const selected = eligible.slice(0, limit);
  selected.forEach((loop, index) => {
    let beats = 0;
    for (const chord of Object.values(loop.chords)) {
      beats += chord.beats;
    }
    lines.push(`RANK ${index + 1} ${loop.id} score=${loopScore(loop)} chords=${Object.keys(loop.chords).length} beats=${beats}`);
  });
  return lines.length > 0 ? lines : ["NONE"];
}

module.exports = { filterEvents, leaderboard };
