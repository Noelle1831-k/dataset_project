"use strict";

const { matching } = require("./query");

const PROFILES = {
  classical: [90, 25, 90, 45],
  electronic: [128, 80, 10, 65],
  jazz: [120, 45, 75, 55],
  pop: [118, 70, 30, 75],
  rock: [140, 85, 20, 60],
};

function distanceTo(track, profile) {
  const bpmGap = Math.abs(track.bpm - profile[0]);
  const energyGap = Math.abs(track.energy - profile[1]);
  const acousticGap = Math.abs(track.acoustic - profile[2]);
  const valenceGap = Math.abs(track.valence - profile[3]);
  return bpmGap * 20 + energyGap * 15 + acousticGap * 10 + valenceGap * 10;
}

function classify(track) {
  let bestGenre = "classical";
  let bestScore = -1;
  const scores = {};
  for (const genre of Object.keys(PROFILES).sort()) {
    const score = 10000 - distanceTo(track, PROFILES[genre]);
    scores[genre] = score;
    if (score > bestScore) {
      bestScore = score;
      bestGenre = genre;
    }
  }
  let runner = -1;
  for (const genre of Object.keys(PROFILES).sort()) {
    if (genre !== bestGenre && scores[genre] > runner) {
      runner = scores[genre];
    }
  }
  return {
    genre: bestGenre,
    confidence: bestScore,
    runner,
    margin: bestScore - runner,
  };
}

function ranked(store, genreFilter, limit) {
  const candidates = matching(store, genreFilter, classify);
  candidates.sort((left, right) => {
    const confidenceGap =
      right.prediction.confidence - left.prediction.confidence;
    if (confidenceGap !== 0) {
      return confidenceGap;
    }
    const energyGap = right.track.energy - left.track.energy;
    if (energyGap !== 0) {
      return energyGap;
    }
    return left.track.id - right.track.id;
  });
  return candidates.slice(0, limit);
}

module.exports = { PROFILES, distanceTo, classify, ranked };
