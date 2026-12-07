"use strict";

const MOODS = ["euphoric", "energetic", "happy", "calm", "melancholic", "mellow", "tense"];
const TEMPO_MIN = 30;
const TEMPO_MAX = 300;

function classify(score, energy, valence) {
  if (score >= 145 && energy >= 80) {
    return "euphoric";
  }
  if (score >= 145) {
    return "energetic";
  }
  if (score >= 105 && valence >= 60) {
    return "happy";
  }
  if (score >= 105) {
    return "calm";
  }
  if (score >= 60 && valence <= 35) {
    return "melancholic";
  }
  if (score >= 60) {
    return "mellow";
  }
  return "tense";
}

class Track {
  constructor(trackId, tempo, energy, valence, acoustic) {
    this.trackId = trackId;
    this.tempo = tempo;
    this.energy = energy;
    this.valence = valence;
    this.acoustic = acoustic;
    this.score = 0;
    this.mood = "tense";
    this.recompute();
  }

  tempoScaled() {
    const span = this.tempo - TEMPO_MIN;
    return Math.floor((span * 100) / (TEMPO_MAX - TEMPO_MIN));
  }

  recompute() {
    const air = 100 - this.acoustic;
    const weighted = this.energy * 6 + this.valence * 2 + this.tempoScaled() + air * 2;
    this.score = Math.floor(weighted / 5);
    this.mood = classify(this.score, this.energy, this.valence);
    return this.score;
  }

  copy() {
    return new Track(this.trackId, this.tempo, this.energy, this.valence, this.acoustic);
  }

  features() {
    return [this.tempo, this.energy, this.valence, this.acoustic];
  }
}

class Store {
  constructor() {
    this.tracks = new Map();
    this.order = [];
    this.revision = 0;
  }

  get(trackId) {
    if (!this.tracks.has(trackId)) {
      return null;
    }
    return this.tracks.get(trackId);
  }

  has(trackId) {
    return this.tracks.has(trackId);
  }

  put(track) {
    if (!this.tracks.has(track.trackId)) {
      this.order.push(track.trackId);
    }
    this.tracks.set(track.trackId, track);
    this.revision += 1;
  }

  remove(trackId) {
    if (!this.tracks.has(trackId)) {
      return null;
    }
    const removed = this.tracks.get(trackId);
    this.tracks.delete(trackId);
    const kept = [];
    for (const existing of this.order) {
      if (existing !== trackId) {
        kept.push(existing);
      }
    }
    this.order = kept;
    this.revision += 1;
    return removed;
  }

  count() {
    return this.tracks.size;
  }

  ids() {
    const result = this.order.slice();
    let index = 1;
    while (index < result.length) {
      const key = result[index];
      let cursor = index - 1;
      while (cursor >= 0 && result[cursor] > key) {
        result[cursor + 1] = result[cursor];
        cursor -= 1;
      }
      result[cursor + 1] = key;
      index += 1;
    }
    return result;
  }

  allTracks() {
    const found = [];
    for (const trackId of this.ids()) {
      found.push(this.tracks.get(trackId));
    }
    return found;
  }
}

module.exports = { MOODS, TEMPO_MIN, TEMPO_MAX, Track, Store, classify };
