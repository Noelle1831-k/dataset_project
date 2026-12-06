"use strict";

const store = require("./store");

const MAX_FRAMES = 32;

class UndoStack {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_FRAMES : limit;
    this.frames = [];
  }

  push(s) {
    const frame = s.clone();
    this.frames.push(frame);
    if (this.frames.length > this.limit) {
      this.frames = this.frames.slice(1);
    }
    return this.frames.length;
  }

  empty() {
    return this.frames.length === 0;
  }

  undo() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  depth() {
    return this.frames.length;
  }

  clear() {
    this.frames = [];
  }
}

function restore(current, frame) {
  if (frame === null || frame === undefined) {
    return current;
  }
  const fresh = new store.Store();
  frame.segments.forEach((segment, sid) => {
    fresh.segments.set(sid, segment.clone());
  });
  fresh.obsTotal = frame.obsTotal;
  fresh.incTotal = frame.incTotal;
  return fresh;
}

module.exports = { UndoStack, restore, MAX_FRAMES };
