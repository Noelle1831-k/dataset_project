"use strict";

const CAPACITY = 200;

class Track {
  constructor(id, bpm, pitch, gain, dur) {
    this.id = id;
    this.bpm = bpm;
    this.pitch = pitch;
    this.gain = gain;
    this.dur = dur;
  }

  copy() {
    return new Track(this.id, this.bpm, this.pitch, this.gain, this.dur);
  }

  field(name) {
    if (name === "bpm") {
      return this.bpm;
    }
    if (name === "pitch") {
      return this.pitch;
    }
    if (name === "gain") {
      return this.gain;
    }
    return this.dur;
  }

  setField(name, value) {
    if (name === "bpm") {
      this.bpm = value;
    } else if (name === "pitch") {
      this.pitch = value;
    } else if (name === "gain") {
      this.gain = value;
    } else {
      this.dur = value;
    }
  }
}

class Store {
  constructor(capacity) {
    this.capacity = capacity === undefined ? CAPACITY : capacity;
    this.items = {};
  }

  size() {
    return Object.keys(this.items).length;
  }

  has(id) {
    return Object.prototype.hasOwnProperty.call(this.items, id);
  }

  get(id) {
    if (!this.has(id)) {
      return null;
    }
    return this.items[id];
  }

  isFull() {
    return this.size() >= this.capacity;
  }

  put(track) {
    if (this.size() >= this.capacity && !this.has(track.id)) {
      return false;
    }
    this.items[track.id] = track;
    return true;
  }

  remove(id) {
    if (!this.has(id)) {
      return null;
    }
    const track = this.items[id];
    delete this.items[id];
    return track;
  }

  ids() {
    return Object.keys(this.items).sort();
  }
}

module.exports = { CAPACITY, Track, Store };
