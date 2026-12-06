"use strict";

const {
  MAX_HISTORY,
  getSong,
  removePlaylist,
  restoreSong,
  setField,
} = require("./store");

function record(store, entry) {
  store.history.push(entry);
  while (store.history.length > MAX_HISTORY) {
    store.history.shift();
  }
}

function depth(store) {
  return store.history.length;
}

function applyInverse(store, entry) {
  const op = entry.op;
  if (op === "ADD") {
    store.songs.delete(entry.id);
  } else if (op === "UPD") {
    const song = getSong(store, entry.id);
    if (song !== undefined) {
      setField(song, entry.field, entry.old);
    }
  } else if (op === "DEL") {
    restoreSong(store, entry.song, entry.placements);
  } else if (op === "GEN") {
    removePlaylist(store, entry.pid);
  }
  return op;
}

function cmdUndo(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  if (store.history.length === 0) {
    return "ERR EMPTY";
  }
  const entry = store.history.pop();
  const op = applyInverse(store, entry);
  return "OK UNDO " + op;
}

module.exports = { record, depth, applyInverse, cmdUndo };
