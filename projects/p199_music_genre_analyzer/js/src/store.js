"use strict";

class Track {
  constructor(trackId, bpm, energy, acoustic, valence, duration) {
    this.id = trackId;
    this.bpm = bpm;
    this.energy = energy;
    this.acoustic = acoustic;
    this.valence = valence;
    this.duration = duration;
  }

  copy() {
    return new Track(this.id, this.bpm, this.energy,
      this.acoustic, this.valence, this.duration);
  }

  asObject() {
    return {
      id: this.id,
      bpm: this.bpm,
      energy: this.energy,
      acoustic: this.acoustic,
      valence: this.valence,
      duration: this.duration,
    };
  }
}

class Store {
  constructor() {
    this.tracks = new Map();
  }

  count() {
    return this.tracks.size;
  }

  has(trackId) {
    return this.tracks.has(trackId);
  }

  get(trackId) {
    const value = this.tracks.get(trackId);
    return value === undefined ? null : value;
  }

  add(track) {
    if (this.tracks.has(track.id)) {
      return false;
    }
    this.tracks.set(track.id, track);
    return true;
  }

  remove(trackId) {
    if (!this.tracks.has(trackId)) {
      return null;
    }
    const value = this.tracks.get(trackId);
    this.tracks.delete(trackId);
    return value;
  }

  ordered() {
    const keys = Array.from(this.tracks.keys()).sort((a, b) => a - b);
    return keys.map((key) => this.tracks.get(key));
  }

  clearActions() {
    this.tracks.forEach((track) => track.copy());
  }
}

module.exports = { Track, Store };
