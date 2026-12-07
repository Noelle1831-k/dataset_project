"use strict";

const {
  MAX_HISTORY,
  addTrack,
  cloneTrack,
  dropTrack,
  getTrack,
} = require("./store");

function initHistory() {
  return [];
}

function record(history, entry) {
  if (history.length >= MAX_HISTORY) {
    history.shift();
  }
  history.push(entry);
}

function recordDef(history, tid) {
  record(history, { kind: "DEF", id: tid });
}

function recordPush(history, tid, prevCount) {
  record(history, { kind: "PUSH", id: tid, prev: prevCount });
}

function recordView(history, tid, zoom, pan, rot) {
  record(history, { kind: "VIEW", id: tid, zoom, pan, rot });
}

function recordDrop(history, track) {
  record(history, { kind: "DROP", id: track.id, snapshot: cloneTrack(track) });
}

function undo(store, history) {
  if (history.length === 0) {
    return "ERR HISTORY_EMPTY";
  }
  const entry = history.pop();
  const kind = entry.kind;
  const tid = entry.id;
  if (kind === "DEF") {
    dropTrack(store, tid);
  } else if (kind === "PUSH") {
    const track = getTrack(store, tid);
    if (track !== null) {
      track.samples.length = entry.prev;
    }
  } else if (kind === "VIEW") {
    const track = getTrack(store, tid);
    if (track !== null) {
      track.zoom = entry.zoom;
      track.pan = entry.pan;
      track.rot = entry.rot;
    }
  } else {
    addTrack(store, cloneTrack(entry.snapshot));
  }
  return "OK UNDO " + kind + " " + tid;
}

module.exports = {
  initHistory,
  recordDef,
  recordPush,
  recordView,
  recordDrop,
  undo,
};
