"use strict";

class History {
  constructor(limit) {
    this.frames = [];
    this.limit = limit === undefined ? 64 : limit;
  }

  push(snapshot, kind, tag) {
    if (this.frames.length >= this.limit) {
      this.frames.shift();
    }
    this.frames.push({ snap: snapshot, kind: kind, tag: tag });
  }

  depth() {
    return this.frames.length;
  }

  lastKind() {
    if (this.frames.length === 0) {
      return "-";
    }
    return this.frames[this.frames.length - 1].kind;
  }

  undo(store) {
    if (this.frames.length === 0) {
      return "OK empty";
    }
    const frame = this.frames.pop();
    store.restore(frame.snap);
    return "OK undo " + frame.kind + " " + frame.tag;
  }

  clear() {
    this.frames = [];
  }
}

function replayForward(store, kind, tag, log) {
  if (kind === "DEL") {
    store.remove(tag);
  }
  log.push(kind + ":" + tag);
  return log.length;
}

function trimHistory(hist, keep) {
  let dropped = 0;
  while (hist.depth() > keep) {
    hist.frames.shift();
    dropped += 1;
  }
  return dropped;
}

module.exports = { History, replayForward, trimHistory };
