"use strict";

const storeMod = require("./store");

const MAX_HIST = 512;

class Op {
  constructor(kind, sid, field, oldValue, newValue, pos, note, styleIdx) {
    this.kind = kind;
    this.sid = sid || "";
    this.field = field || "";
    this.old = oldValue || 0;
    this.new = newValue || 0;
    this.pos = pos === undefined ? -1 : pos;
    this.note = note || null;
    this.styleIdx = styleIdx || 0;
  }
}

class History {
  constructor() {
    this.ops = [];
  }

  record(op) {
    if (this.ops.length >= MAX_HIST) {
      this.ops.shift();
    }
    this.ops.push(op);
  }

  depth() {
    return this.ops.length;
  }

  undo(store) {
    if (this.ops.length === 0) {
      return "ERR NO_UNDO";
    }
    const op = this.ops.pop();
    return applyInverse(store, op);
  }
}

function applyInverse(store, op) {
  if (op.kind === "ADD" || op.kind === "COPY") {
    const idx = store.find(op.sid);
    if (idx >= 0) {
      store.removeAt(idx);
    }
    return "OK UNDO " + op.kind + " " + op.sid;
  }
  if (op.kind === "SET") {
    const ev = store.get(op.sid);
    if (ev !== null) {
      if (op.field === "pitch") {
        ev.pitch = op.old;
      } else if (op.field === "dur") {
        ev.dur = op.old;
      } else if (op.field === "vel") {
        ev.vel = op.old;
      }
    }
    return "OK UNDO SET " + op.sid;
  }
  if (op.kind === "DEL") {
    if (op.note !== null) {
      store.insertAt(op.pos, op.note.clone());
    }
    return "OK UNDO DEL " + op.sid;
  }
  if (op.kind === "STYLE") {
    if (op.styleIdx >= 0 && op.styleIdx < storeMod.STYLES.length) {
      store.styleIdx = op.styleIdx;
    }
    return "OK UNDO STYLE " + storeMod.STYLES[store.styleIdx].name;
  }
  return "ERR NO_UNDO";
}

module.exports = { Op, History, applyInverse, MAX_HIST };
