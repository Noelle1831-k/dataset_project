"use strict";

const { ACTIVE } = require("./store");

const LOG_LIMIT = 4096;

class UndoLog {
  constructor() {
    this.records = [];
  }

  push(kind, tid, prevA, prevB) {
    if (this.records.length >= LOG_LIMIT) {
      this.records.shift();
    }
    this.records.push([kind, tid, prevA, prevB]);
  }

  depth() {
    return this.records.length;
  }

  undo(store) {
    if (this.records.length === 0) {
      return "ERR EMPTY";
    }
    const record = this.records.pop();
    const kind = record[0];
    const tid = record[1];
    const prevA = record[2];
    const prevB = record[3];
    const track = store.tracks.get(tid);
    if (track === undefined) {
      return "ERR NOENT";
    }
    if (kind === "load") {
      track.cues.length = 0;
      track.state = 0;
    } else if (kind === "cue") {
      if (track.cues.length === 0) {
        return "ERR EMPTY";
      }
      track.cues.pop();
    } else if (kind === "shift") {
      track.offset = prevA;
    } else if (kind === "drift") {
      track.bp = prevB;
    } else if (kind === "drop") {
      track.state = ACTIVE;
    } else {
      return "ERR ARGS";
    }
    return "OK " + this.records.length;
  }
}

module.exports = { UndoLog };
