"use strict";

const storeModule = require("./store");

const MAX_HISTORY = 200;

class History {
  constructor() {
    this.actions = [];
  }

  size() {
    return this.actions.length;
  }

  record(action) {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push(action);
  }

  pop() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }
}

function applyUndo(store, history) {
  const action = history.pop();
  if (action === null) {
    return "ERR EMPTYHIST";
  }
  if (action.op === "def") {
    store.removeAt(store.findIndex(action.id));
    return "OK UNDO def";
  }
  if (action.op === "key") {
    const track = store.find(action.id);
    if (track !== null) {
      storeModule.removeKey(track, action.frame);
    }
    return "OK UNDO key";
  }
  if (action.op === "del") {
    if (store.findIndex(action.track.id) < 0) {
      store.add(action.track);
    }
    return "OK UNDO del";
  }
  return "ERR CMD";
}

module.exports = { MAX_HISTORY, History, applyUndo };
