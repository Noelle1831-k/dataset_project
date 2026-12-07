"use strict";

const { MAX_ENTRIES, MAX_HISTORY } = require("./parser");

class Entry {
  constructor(sid, sport, game, score, minutes, stat, seq) {
    this.sid = sid;
    this.sport = sport;
    this.game = game;
    this.score = score;
    this.minutes = minutes;
    this.stat = stat;
    this.seq = seq;
  }

  copy() {
    return new Entry(this.sid, this.sport, this.game,
      this.score, this.minutes, this.stat, this.seq);
  }
}

class Tracker {
  constructor() {
    this.entries = new Map();
    this.hist = [];
    this.seq = 0;
  }

  count() {
    return this.entries.size;
  }

  get(sid) {
    return this.entries.get(sid);
  }

  nextSeq() {
    this.seq += 1;
    return this.seq;
  }

  put(entry) {
    this.entries.set(entry.sid, entry);
  }

  drop(sid) {
    this.entries.delete(sid);
  }

  isFull() {
    return this.entries.size >= MAX_ENTRIES;
  }

  scan() {
    return Array.from(this.entries.values());
  }

  snapshot() {
    const snap = new Map();
    for (const [sid, entry] of this.entries) {
      snap.set(sid, entry.copy());
    }
    return snap;
  }

  restore(snap) {
    this.entries = new Map();
    for (const [sid, entry] of snap) {
      this.entries.set(sid, entry.copy());
    }
  }

  clear() {
    this.entries = new Map();
    this.hist = [];
    this.seq = 0;
  }
}

function newTracker() {
  return new Tracker();
}

function pushHistory(tracker, record) {
  tracker.hist.push(record);
  while (tracker.hist.length > MAX_HISTORY) {
    tracker.hist.shift();
  }
}

module.exports = { Entry, Tracker, newTracker, pushHistory };
