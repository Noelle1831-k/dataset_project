"use strict";

const KIND_ADD = 1;
const KIND_MOVE = 2;
const KIND_LUM = 3;
const MARK_LIMIT = 1024;

class History {
  constructor(markLimit = MARK_LIMIT) {
    this.entries = [];
    this.marks = [];
    this.markLimit = markLimit;
  }

  begin() {
    this.marks.push(this.entries.length);
    if (this.marks.length > this.markLimit) {
      const cut = this.marks[1];
      this.entries.splice(0, cut);
      this.marks = this.marks.slice(1).map((mark) => mark - cut);
    }
  }

  recordAdd(fid) {
    this.entries.push([KIND_ADD, fid, 0, 0, 0]);
  }

  recordMove(fid, oldX, oldY) {
    this.entries.push([KIND_MOVE, fid, oldX, oldY, 0]);
  }

  recordLum(fid, oldLum) {
    this.entries.push([KIND_LUM, fid, 0, 0, oldLum]);
  }

  depth() {
    return this.marks.length;
  }

  undo(store) {
    if (this.marks.length === 0) {
      return null;
    }
    const cut = this.marks.pop();
    let replayed = 0;
    while (this.entries.length > cut) {
      const entry = this.entries.pop();
      replayed += 1;
      const kind = entry[0];
      const fid = entry[1];
      if (kind === KIND_ADD) {
        store.erase(fid);
        continue;
      }
      const frame = store.find(fid);
      if (frame === undefined) {
        continue;
      }
      if (kind === KIND_MOVE) {
        frame.x = entry[2];
        frame.y = entry[3];
      } else if (kind === KIND_LUM) {
        frame.lum = entry[4];
      }
    }
    return replayed;
  }
}

module.exports = { KIND_ADD, KIND_MOVE, KIND_LUM, History };
