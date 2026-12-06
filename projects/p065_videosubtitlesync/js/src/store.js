"use strict";

const MAX_TRACKS = 64;
const MAX_CUES = 2000;
const MAX_OFFSET = 2000000;
const MIN_BP = 5000;
const MAX_BP = 20000;
const ACTIVE = 1;

class Cue {
  constructor(start, end, text) {
    this.start = start;
    this.end = end;
    this.text = text;
  }
}

class Track {
  constructor(tid, videoHash, fps, cap) {
    this.tid = tid;
    this.videoHash = videoHash;
    this.fps = fps;
    this.cap = cap;
    this.cues = [];
    this.offset = 0;
    this.bp = 10000;
    this.state = ACTIVE;
  }

  roomLeft() {
    return this.cap - this.cues.length;
  }
}

class Store {
  constructor() {
    this.tracks = new Map();
    this.order = [];
  }

  find(tid) {
    const track = this.tracks.get(tid);
    if (track === undefined || track.state !== ACTIVE) {
      return null;
    }
    return track;
  }

  acquire(tid, videoHash, fps, cap) {
    if (this.tracks.has(tid) || this.tracks.size >= MAX_TRACKS || cap > MAX_CUES) {
      return null;
    }
    const track = new Track(tid, videoHash, fps, cap);
    this.tracks.set(tid, track);
    this.order.push(tid);
    return track;
  }

  revive(tid) {
    const track = this.tracks.get(tid);
    if (track === undefined) {
      return null;
    }
    track.state = ACTIVE;
    return track;
  }

  activeTracks() {
    const result = [];
    for (const tid of this.order) {
      const track = this.tracks.get(tid);
      if (track.state === ACTIVE) {
        result.push(track);
      }
    }
    return result;
  }

  activeCount() {
    return this.activeTracks().length;
  }
}

function scaled(raw, bp) {
  return Math.floor((raw * bp + 5000) / 10000);
}

function effectiveStart(track, cue) {
  const value = scaled(cue.start, track.bp) + track.offset;
  return value < 0 ? 0 : value;
}

function effectiveEnd(track, cue) {
  const value = scaled(cue.end, track.bp) + track.offset;
  return value < 0 ? 0 : value;
}

function effectiveDuration(track, cue) {
  const span = effectiveEnd(track, cue) - effectiveStart(track, cue);
  return span < 0 ? 0 : span;
}

module.exports = {
  MAX_TRACKS, MAX_CUES, MAX_OFFSET, MIN_BP, MAX_BP, ACTIVE,
  Cue, Track, Store, effectiveStart, effectiveEnd, effectiveDuration,
};
