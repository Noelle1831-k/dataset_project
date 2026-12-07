"use strict";

const GENRES = ["rock", "pop", "jazz", "electronic", "hiphop", "classical", "folk", "ambient"];
const HIGH_CONFIDENCE = 8500;
const MEDIUM_CONFIDENCE = 6500;
const MIN_TEMPO = 40;
const MAX_TEMPO = 300;

function genreValid(value) {
  return GENRES.includes(value);
}

function rangesValid(confidence, energy, tempo) {
  return confidence >= 0 && confidence <= 10000 &&
    energy >= 0 && energy <= 100 && tempo >= MIN_TEMPO && tempo <= MAX_TEMPO;
}

function createTrack(id, genre, confidence, energy, tempo) {
  return { id, genre, confidence, energy, tempo };
}

function withUpdates(track, changes) {
  return {
    id: track.id,
    genre: track.genre,
    confidence: changes.confidence !== undefined ? changes.confidence : track.confidence,
    energy: changes.energy !== undefined ? changes.energy : track.energy,
    tempo: changes.tempo !== undefined ? changes.tempo : track.tempo,
  };
}

function tierFor(confidence) {
  if (confidence >= HIGH_CONFIDENCE) {
    return "high";
  }
  if (confidence >= MEDIUM_CONFIDENCE) {
    return "medium";
  }
  return "low";
}

module.exports = { GENRES, genreValid, rangesValid, createTrack, withUpdates, tierFor };
