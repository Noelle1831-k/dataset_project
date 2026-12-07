"use strict";

const MAX_TRACKS = 200;

class Track {
  constructor(trackId, instrument, pattern, beats, gain, active) {
    this.id = trackId;
    this.instrument = instrument;
    this.pattern = pattern;
    this.beats = beats;
    this.bars = Math.floor((beats + 3) / 4);
    this.gain = gain === undefined ? 80 : gain;
    this.active = active === undefined ? 1 : active;
  }

  copy() {
    return new Track(this.id, this.instrument, this.pattern,
      this.beats, this.gain, this.active);
  }
}

class Store {
  constructor() {
    this.tempo = 120;
    this.tracks = new Map();
  }

  has(trackId) {
    return this.tracks.has(trackId);
  }

  get(trackId) {
    if (!this.tracks.has(trackId)) {
      return undefined;
    }
    return this.tracks.get(trackId);
  }

  put(track) {
    this.tracks.set(track.id, track);
  }

  remove(trackId) {
    if (this.tracks.has(trackId)) {
      this.tracks.delete(trackId);
    }
  }

  count() {
    return this.tracks.size;
  }

  allTracks() {
    return Array.from(this.tracks.values());
  }

  isFull() {
    return this.tracks.size >= MAX_TRACKS;
  }
}

module.exports = { MAX_TRACKS, Track, Store };
