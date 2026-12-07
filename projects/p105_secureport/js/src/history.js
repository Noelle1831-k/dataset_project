"use strict";

const store = require("./store");

const MAX_HISTORY = 512;

function newHistory() {
  return [];
}

function push(hist, kind, pid, snapshot) {
  if (hist.length >= MAX_HISTORY) {
    hist.splice(0, 1);
  }
  hist.push({ kind: kind, id: pid, snapshot: snapshot });
}

function depth(hist) {
  return hist.length;
}

function lastKind(hist) {
  if (hist.length === 0) {
    return null;
  }
  return hist[hist.length - 1].kind;
}

function replay(registry, record) {
  const kind = record.kind;
  const pid = record.id;
  if (kind === "ADD") {
    store.removePort(registry, pid);
  } else if (kind === "DEL") {
    store.insertPort(registry, Object.assign({}, record.snapshot));
  } else {
    store.replacePort(registry, pid, record.snapshot);
  }
}

function undo(registry, hist) {
  if (hist.length === 0) {
    return ["ERR EMPTY"];
  }
  const record = hist.pop();
  replay(registry, record);
  return ["OK UNDO " + record.kind];
}

module.exports = { MAX_HISTORY, newHistory, push, depth, lastKind, replay, undo };
