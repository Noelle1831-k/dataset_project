"use strict";

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.actions = [];
  }

  record(kind, songId, index = 0, oldText = "") {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push({ kind, songId, index, oldText });
  }

  empty() {
    return this.actions.length === 0;
  }

  undo(store) {
    if (this.actions.length === 0) {
      return "ERR EMPTY_HISTORY";
    }
    const action = this.actions.pop();
    const song = store.find(action.songId);
    if (action.kind === "CREATE") {
      store.drop(action.songId);
    } else if (action.kind === "ADD") {
      if (song === undefined) {
        return "ERR NO_SONG";
      }
      store.popLast(song);
    } else if (action.kind === "SET") {
      if (song === undefined) {
        return "ERR NO_SONG";
      }
      store.setLine(song, action.index, action.oldText);
    } else if (action.kind === "DEL") {
      if (song === undefined) {
        return "ERR NO_SONG";
      }
      store.insertLine(song, action.index, action.oldText);
    } else {
      return "ERR CMD";
    }
    return "OK UNDO " + action.kind + " " + action.songId;
  }
}

module.exports = { MAX_HISTORY, History };
