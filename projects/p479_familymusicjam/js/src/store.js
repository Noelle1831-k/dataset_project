"use strict";

function makeTrack(tid, instrument, tempo, start, duration, volume, muted) {
  return {
    id: tid,
    instrument: instrument,
    tempo: tempo,
    start: start,
    duration: duration,
    volume: volume,
    muted: muted,
  };
}

function trackScore(tr) {
  const base = Math.floor(tr.duration / 100) * tr.tempo;
  if (tr.muted === 1) {
    return base;
  }
  return base + tr.volume * 10;
}

function compareText(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.tracks = new Map();
  }

  add(tr) {
    if (this.tracks.has(tr.id)) {
      return false;
    }
    this.tracks.set(tr.id, tr);
    return true;
  }

  get(tid) {
    if (!this.tracks.has(tid)) {
      return null;
    }
    return this.tracks.get(tid);
  }

  remove(tid) {
    if (!this.tracks.has(tid)) {
      return null;
    }
    const tr = this.tracks.get(tid);
    this.tracks.delete(tid);
    return tr;
  }

  count() {
    return this.tracks.size;
  }

  all() {
    const rows = [];
    this.tracks.forEach((value) => {
      rows.push(value);
    });
    return rows;
  }

  ids() {
    const keys = [];
    this.tracks.forEach((value, key) => {
      keys.push(key);
    });
    keys.sort(compareText);
    return keys;
  }
}

module.exports = { makeTrack, trackScore, compareText, Store };
