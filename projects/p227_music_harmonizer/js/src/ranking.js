const { trackLine } = require("./query");

function precedes(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  if (left.level !== right.level) {
    return left.level > right.level;
  }
  return left.id < right.id;
}

function compareTracks(left, right) {
  if (precedes(left, right)) {
    return -1;
  }
  if (precedes(right, left)) {
    return 1;
  }
  return 0;
}

function rankedTracks(store) {
  return store.tracks.slice().sort(compareTracks);
}

function topTracks(store, limit) {
  const ordered = rankedTracks(store);
  if (limit < ordered.length) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function rankingLines(store, limit) {
  const selected = topTracks(store, limit);
  const lines = selected.map(trackLine);
  lines.push("TOTAL " + selected.length);
  return lines;
}

module.exports = { precedes, compareTracks, rankedTracks, topTracks, rankingLines };
