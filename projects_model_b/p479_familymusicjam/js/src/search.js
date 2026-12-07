"use strict";

// Predicate filtering, multi-key ordering and top-K selection.

const domain = require("./domain");

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function scoreCompare(a, b) {
  // Score desc, skill desc, tempo asc, id asc.
  const scoreA = domain.trackScore(a);
  const scoreB = domain.trackScore(b);
  if (scoreA !== scoreB) {
    return scoreB - scoreA;
  }
  if (a.level !== b.level) {
    return b.level - a.level;
  }
  if (a.tempo !== b.tempo) {
    return a.tempo - b.tempo;
  }
  return compareId(a.id, b.id);
}

function sortTracks(tracks, mode) {
  const items = tracks.slice();
  if (mode === "id") {
    return items.sort((a, b) => compareId(a.id, b.id));
  }
  if (mode === "tempo") {
    return items.sort((a, b) => (a.tempo !== b.tempo ? a.tempo - b.tempo : compareId(a.id, b.id)));
  }
  if (mode === "bars") {
    return items.sort((a, b) => (a.bars !== b.bars ? b.bars - a.bars : compareId(a.id, b.id)));
  }
  return items.sort(scoreCompare);
}

function accepts(track, instrument, minLevel, maxTempo) {
  if (instrument !== null && track.instrument !== instrument) {
    return false;
  }
  if (minLevel !== null && track.level < minLevel) {
    return false;
  }
  if (maxTempo !== null && track.tempo > maxTempo) {
    return false;
  }
  return true;
}

function filterTracks(tracks, instrument, minLevel, maxTempo, mode) {
  const selected = [];
  let index = 0;
  while (index < tracks.length) {
    const track = tracks[index];
    index += 1;
    if (!accepts(track, instrument, minLevel, maxTempo)) {
      continue;
    }
    selected.push(track);
  }
  return sortTracks(selected, mode);
}

function topK(tracks, k) {
  const ordered = sortTracks(tracks, "score");
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

module.exports = { compareId, scoreCompare, sortTracks, accepts, filterTracks, topK };
