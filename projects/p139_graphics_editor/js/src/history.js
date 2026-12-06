"use strict";

const MAX_HISTORY = 32;

class History {
  constructor(store) {
    this.store = store;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push() {
    const frame = this.store.capture();
    if (this.frames.length >= MAX_HISTORY) {
      const trimmed = [];
      for (let i = 1; i < this.frames.length; i += 1) {
        trimmed.push(this.frames[i]);
      }
      this.frames = trimmed;
    }
    this.frames.push(frame);
    return frame;
  }

  drop() {
    if (this.frames.length === 0) {
      return false;
    }
    this.frames.pop();
    return true;
  }

  canUndo() {
    return this.frames.length > 0;
  }

  undo() {
    if (this.frames.length === 0) {
      return false;
    }
    const frame = this.frames.pop();
    this.store.restore(frame);
    return true;
  }

  clear() {
    this.frames = [];
    return 0;
  }

  depthLabel() {
    const depth = this.frames.length;
    if (depth === 0) {
      return "empty";
    }
    if (depth === 1) {
      return "single";
    }
    return "stacked";
  }
}

function guardedApply(history, fn) {
  history.push();
  const err = fn();
  if (err !== null) {
    history.drop();
    return err;
  }
  return null;
}

function replayCheck(store, frame) {
  store.restore(frame);
  let seen = 0;
  const items = store.all();
  for (let i = 0; i < items.length; i += 1) {
    if (items[i].w <= 0 || items[i].h <= 0) {
      return false;
    }
    seen += 1;
  }
  return seen >= 0;
}

module.exports = {
  MAX_HISTORY,
  History,
  guardedApply,
  replayCheck,
};
