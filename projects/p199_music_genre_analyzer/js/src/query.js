"use strict";

function allPredictions(store, classifier) {
  const results = [];
  for (const track of store.ordered()) {
    const prediction = classifier(track);
    results.push({ track, prediction });
  }
  return results;
}

function matching(store, genreFilter, classifier) {
  const results = [];
  for (const track of store.ordered()) {
    const prediction = classifier(track);
    if (genreFilter === "ALL" || prediction.genre === genreFilter) {
      results.push({ track, prediction });
    }
  }
  return results;
}

function countsByGenre(store, classifier) {
  const counts = {};
  for (const track of store.ordered()) {
    const genre = classifier(track).genre;
    counts[genre] = (counts[genre] || 0) + 1;
  }
  return counts;
}

function topGenre(counts) {
  const names = Object.keys(counts).sort();
  if (names.length === 0) {
    return ["NONE", 0];
  }
  let best = "NONE";
  let bestCount = -1;
  for (const genre of names) {
    const count = counts[genre];
    if (count > bestCount) {
      best = genre;
      bestCount = count;
    }
  }
  return [best, bestCount];
}

function findById(store, trackId) {
  const track = store.get(trackId);
  return track === null ? null : { track, prediction: null };
}

module.exports = {
  allPredictions,
  matching,
  countsByGenre,
  topGenre,
  findById,
};
