"use strict";

// Core entity containers, lookup helpers and whole-state snapshots.

const VERS_CAP = 8;
const UNDO_CAP = 32;
const MAX_NOTES = 512;
const MAX_DEVICES = 128;

class Note {
  constructor(nid, title, body, tag, stamp) {
    this.id = nid;
    this.title = title;
    this.body = body;
    this.tag = tag;
    this.rev = 1;
    this.modSeq = stamp;
    this.versions = [[1, body]];
    this.vnext = 2;
  }

  record(body) {
    this.versions.push([this.vnext, body]);
    this.vnext += 1;
    while (this.versions.length > VERS_CAP) {
      this.versions.shift();
    }
  }

  findVersion(seq) {
    for (let i = 0; i < this.versions.length; i += 1) {
      if (this.versions[i][0] === seq) {
        return this.versions[i][1];
      }
    }
    return null;
  }

  clone() {
    const copy = new Note(this.id, this.title, this.body, this.tag, this.modSeq);
    copy.rev = this.rev;
    copy.versions = this.versions.map((entry) => [entry[0], entry[1]]);
    copy.vnext = this.vnext;
    return copy;
  }
}

class Store {
  constructor() {
    this.notes = {};
    this.devices = {};
    this.seq = 0;
    this.counters = {
      create: 0,
      edit: 0,
      tag: 0,
      del: 0,
      restore: 0,
      sync: 0,
      synced: 0,
    };
  }

  nextSeq() {
    this.seq += 1;
    return this.seq;
  }

  get(nid) {
    if (!Object.prototype.hasOwnProperty.call(this.notes, nid)) {
      return null;
    }
    return this.notes[nid];
  }

  put(note) {
    this.notes[note.id] = note;
  }

  remove(nid) {
    if (Object.prototype.hasOwnProperty.call(this.notes, nid)) {
      delete this.notes[nid];
      return true;
    }
    return false;
  }

  liveCount() {
    return Object.keys(this.notes).length;
  }

  bump(key, amount) {
    const step = amount === undefined ? 1 : amount;
    this.counters[key] = (this.counters[key] || 0) + step;
  }

  snapshot() {
    const notes = {};
    for (const key of Object.keys(this.notes)) {
      notes[key] = this.notes[key].clone();
    }
    return {
      notes,
      devices: Object.assign({}, this.devices),
      seq: this.seq,
      counters: Object.assign({}, this.counters),
    };
  }

  restoreSnapshot(snap) {
    this.notes = {};
    for (const key of Object.keys(snap.notes)) {
      this.notes[key] = snap.notes[key].clone();
    }
    this.devices = Object.assign({}, snap.devices);
    this.seq = snap.seq;
    this.counters = Object.assign({}, snap.counters);
  }
}

function findNote(store, nid) {
  if (nid === null || nid === undefined || nid === "") {
    return null;
  }
  return store.get(nid);
}

module.exports = { VERS_CAP, UNDO_CAP, MAX_NOTES, MAX_DEVICES, Note, Store, findNote };
