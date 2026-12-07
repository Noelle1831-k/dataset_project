"use strict";

const { HISTORY_CAP } = require("./parser");
const { Record } = require("./store");

const KIND_DELETE = 1;
const KIND_UPDATE = 2;
const KIND_ADD = 3;

class History {
  constructor() {
    this.ops = [];
  }

  reset() {
    this.ops = [];
  }

  size() {
    return this.ops.length;
  }

  pushDelete(rid) {
    this.push({ kind: KIND_DELETE, id: rid, athlete: "", sport: "", score: 0, frames: 0 });
  }

  pushUpdate(rid, score, frames) {
    this.push({ kind: KIND_UPDATE, id: rid, athlete: "", sport: "", score, frames });
  }

  pushAdd(rec) {
    this.push({ kind: KIND_ADD, id: rec.id, athlete: rec.athlete, sport: rec.sport, score: rec.score, frames: rec.frames });
  }

  push(op) {
    while (this.ops.length >= HISTORY_CAP) {
      this.ops.shift();
    }
    this.ops.push(op);
  }

  undo(store) {
    if (this.ops.length === 0) {
      return "ERR EMPTY_HISTORY";
    }
    const op = this.ops.pop();
    if (op.kind === KIND_DELETE) {
      store.remove(op.id);
    } else if (op.kind === KIND_UPDATE) {
      const rec = store.get(op.id);
      if (rec !== null) {
        rec.score = op.score;
        rec.frames = op.frames;
      }
    } else {
      store.insert(new Record(op.id, op.athlete, op.sport, op.score, op.frames));
    }
    return "OK UNDO " + op.id;
  }
}

module.exports = { History, KIND_DELETE, KIND_UPDATE, KIND_ADD };
