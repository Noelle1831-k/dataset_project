"use strict";

const { MAX_HISTORY } = require("./store");

class Snapshot {
  constructor(existed, prev) {
    this.existed = existed;
    this.prev = prev;
  }
}

function depth(store) {
  return store.history.length;
}

function record(store, existed, prev) {
  store.history.push(new Snapshot(existed, prev));
  while (store.history.length > MAX_HISTORY) {
    store.history.shift();
  }
}

function undo(store) {
  if (store.history.length === 0) {
    return "ERR EMPTY";
  }
  const snap = store.history.pop();
  if (snap.existed) {
    const idx = store.findIndex(snap.prev.sid);
    if (idx < 0) {
      store.skills.push(snap.prev);
    } else {
      store.skills[idx] = snap.prev;
    }
  } else {
    const idx = store.findIndex(snap.prev.sid);
    if (idx >= 0) {
      store.removeAt(idx);
    }
  }
  return "OK UNDO " + store.history.length;
}

module.exports = { Snapshot, depth, record, undo };
