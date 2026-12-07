"use strict";

const MAX_TRACKS = 32;
const MAX_CHORDS = 24;
const MAX_HISTORY = 64;

const QUALITY_INTERVALS = [
  [0, 4, 7],
  [0, 3, 7],
  [0, 3, 6],
  [0, 4, 8],
  [0, 4, 7, 10],
  [0, 3, 7, 10],
  [0, 4, 7, 11],
];
const QUALITY_TENSION = [0, 1, 3, 4, 2, 2, 1];
const MAJOR_SCALE = [0, 2, 4, 5, 7, 9, 11];
const MINOR_SCALE = [0, 2, 3, 5, 7, 8, 10];

class Track {
  constructor(tid, root, mode, tempo, chords) {
    this.tid = tid;
    this.root = root;
    this.mode = mode;
    this.tempo = tempo;
    this.chords = chords.slice();
  }

  clone() {
    const copied = [];
    for (let i = 0; i < this.chords.length; i += 1) {
      const chord = this.chords[i];
      copied.push({ pc: chord.pc, qual: chord.qual });
    }
    return new Track(this.tid, this.root, this.mode, this.tempo, copied);
  }

  length() {
    return this.chords.length;
  }
}

class Store {
  constructor() {
    this.tracks = new Map();
    this.order = [];
  }

  get(tid) {
    const track = this.tracks.get(tid);
    return track === undefined ? null : track;
  }

  exists(tid) {
    return this.tracks.has(tid);
  }

  count() {
    return this.order.length;
  }

  put(track) {
    if (!this.tracks.has(track.tid)) {
      this.order.push(track.tid);
    }
    this.tracks.set(track.tid, track);
  }

  remove(tid) {
    if (this.tracks.has(tid)) {
      this.tracks.delete(tid);
      const at = this.order.indexOf(tid);
      if (at >= 0) {
        this.order.splice(at, 1);
      }
    }
  }

  restore(tid, snapshot) {
    if (snapshot === null) {
      this.remove(tid);
      return;
    }
    this.put(snapshot.clone());
  }

  allTracks() {
    const rows = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const track = this.tracks.get(this.order[i]);
      if (track !== undefined) {
        rows.push(track);
      }
    }
    return rows;
  }
}

module.exports = {
  MAX_TRACKS: MAX_TRACKS,
  MAX_CHORDS: MAX_CHORDS,
  MAX_HISTORY: MAX_HISTORY,
  QUALITY_INTERVALS: QUALITY_INTERVALS,
  QUALITY_TENSION: QUALITY_TENSION,
  MAJOR_SCALE: MAJOR_SCALE,
  MINOR_SCALE: MINOR_SCALE,
  Track: Track,
  Store: Store,
};
