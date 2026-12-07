"use strict";

const MAX_EVENTS = 256;

const STYLES = [
  { name: "RAW", tempo: 60, mask: 0xfff },
  { name: "POP", tempo: 120, mask: (1 << 0) | (1 << 2) | (1 << 4) | (1 << 5) | (1 << 7) | (1 << 9) | (1 << 11) },
  { name: "JAZZ", tempo: 96, mask: (1 << 0) | (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 10) },
  { name: "FOLK", tempo: 100, mask: (1 << 0) | (1 << 2) | (1 << 4) | (1 << 7) | (1 << 9) },
  { name: "CLASSICAL", tempo: 88, mask: (1 << 0) | (1 << 2) | (1 << 3) | (1 << 5) | (1 << 7) | (1 << 8) | (1 << 11) },
];

class Note {
  constructor(sid, pitch, dur, vel) {
    this.id = sid;
    this.pitch = pitch;
    this.dur = dur;
    this.vel = vel;
  }

  clone() {
    return new Note(this.id, this.pitch, this.dur, this.vel);
  }
}

class Store {
  constructor() {
    this.events = [];
    this.styleIdx = 0;
  }

  styleName() {
    return STYLES[this.styleIdx].name;
  }

  tempo() {
    return STYLES[this.styleIdx].tempo;
  }

  mask() {
    return STYLES[this.styleIdx].mask;
  }

  count() {
    return this.events.length;
  }

  find(sid) {
    for (let i = 0; i < this.events.length; i += 1) {
      if (this.events[i].id === sid) {
        return i;
      }
    }
    return -1;
  }

  get(sid) {
    const idx = this.find(sid);
    if (idx < 0) {
      return null;
    }
    return this.events[idx];
  }

  append(ev) {
    if (this.events.length >= MAX_EVENTS) {
      return -1;
    }
    this.events.push(ev);
    return this.events.length - 1;
  }

  insertAt(pos, ev) {
    if (this.events.length >= MAX_EVENTS) {
      return -1;
    }
    let at = pos < 0 ? 0 : pos;
    if (at > this.events.length) {
      at = this.events.length;
    }
    this.events.splice(at, 0, ev);
    return at;
  }

  removeAt(pos) {
    if (pos < 0 || pos >= this.events.length) {
      return null;
    }
    const rows = this.events.splice(pos, 1);
    return rows[0];
  }
}

function styleIndex(name) {
  for (let i = 0; i < STYLES.length; i += 1) {
    if (STYLES[i].name === name) {
      return i;
    }
  }
  return -1;
}

module.exports = { Note, Store, STYLES, MAX_EVENTS, styleIndex };
