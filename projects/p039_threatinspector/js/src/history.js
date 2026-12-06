"use strict";

const LIMIT = 250;

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    if (this.entries.length >= LIMIT) {
      this.entries.shift();
    }
    this.entries.push(entry);
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

function recordUpdate(st, fid, snap) {
  const rec = st.get(fid);
  if (rec === null) {
    return;
  }
  rec.score = snap[2];
  rec.size = snap[3];
  rec.cls = snap[4];
  rec.flags = snap[5];
  rec.quarantined = snap[6];
}

function applyUndo(st, hist) {
  const entry = hist.pop();
  if (entry === null) {
    return ["ERR EMPTY_HISTORY"];
  }
  const kind = entry.kind;
  const fid = entry.id;
  if (kind === "ADD") {
    st.erase(fid);
  } else if (kind === "REMOVE") {
    st.rebuild(entry.snapshot);
  } else {
    recordUpdate(st, fid, entry.snapshot);
  }
  return ["OK UNDO " + kind + " " + fid];
}

module.exports = { LIMIT, History, recordUpdate, applyUndo };
