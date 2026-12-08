"use strict";

const { chordScore, renderChord } = require("./domain");

function matches(chord, filters) {
  if (filters.root !== undefined && chord.root !== filters.root) {
    return false;
  }
  if (filters.quality !== undefined && chord.quality !== filters.quality) {
    return false;
  }
  if (filters.min_beats !== undefined && chord.beats < filters.min_beats) {
    return false;
  }
  if (filters.max_beats !== undefined && chord.beats > filters.max_beats) {
    return false;
  }
  return true;
}

function selectChords(registry, filters) {
  return registry.order
    .map((cid) => registry.items[cid])
    .filter((chord) => matches(chord, filters));
}

function compareScore(registry, left, right) {
  const leftScore = chordScore(left, registry.previousRoot(left.cid));
  const rightScore = chordScore(right, registry.previousRoot(right.cid));
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.cid === right.cid) {
    return 0;
  }
  return left.cid < right.cid ? -1 : 1;
}

function renderResults(registry, filters) {
  const chosen = selectChords(registry, filters);
  if (filters.sort === "score") {
    chosen.sort((left, right) => compareScore(registry, left, right));
  } else {
    chosen.sort((left, right) => {
      if (left.cid === right.cid) {
        return 0;
      }
      return left.cid < right.cid ? -1 : 1;
    });
  }
  const limited = filters.limit === undefined ? chosen : chosen.slice(0, filters.limit);
  const lines = [`MATCH ${limited.length}`];
  for (const chord of limited) {
    lines.push(renderChord(chord, registry.previousRoot(chord.cid)));
  }
  return lines;
}

module.exports = { matches, selectChords, renderResults };
