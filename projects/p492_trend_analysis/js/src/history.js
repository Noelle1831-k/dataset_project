const { storeGet, storeRemove, storeRestore } = require("./store");

class History {
  constructor() {
    this.frames = [];
  }

  push(frame) {
    if (frame === null || frame === undefined) {
      return;
    }
    this.frames.push(frame);
    if (this.frames.length > 4096) {
      this.frames.shift();
    }
  }

  depth() {
    return this.frames.length;
  }

  isEmpty() {
    return this.frames.length === 0;
  }

  pop() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }
}

function applyInverse(store, frame) {
  if (frame === null) {
    return "ERR EMPTY";
  }
  const kind = frame.kind;
  const aid = frame.id;
  const before = frame.before;
  if (kind === "ADD") {
    storeRemove(store, aid);
    return "OK ADD-" + aid;
  }
  if (kind === "DEL") {
    storeRestore(store, before);
    return "OK DEL-" + aid;
  }
  if (kind === "UPD") {
    const current = storeGet(store, aid);
    if (current === null) {
      storeRestore(store, before);
    } else {
      current.score = before.score;
      current.sent = before.sent;
    }
    return "OK UPD-" + aid;
  }
  if (kind === "VIEW") {
    const current = storeGet(store, aid);
    if (current === null) {
      storeRestore(store, before);
    } else {
      current.views = before.views;
    }
    return "OK VIEW-" + aid;
  }
  return "ERR ARGS";
}

function undo(store, hist) {
  if (hist.isEmpty()) {
    return "ERR EMPTY";
  }
  const frame = hist.pop();
  applyInverse(store, frame);
  return "OK UNDO " + hist.depth();
}

module.exports = { History, applyInverse, undo };
