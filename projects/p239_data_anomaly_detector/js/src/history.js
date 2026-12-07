"use strict";

const HISTORY_LIMIT = 200;

function makeSet(ident, value) {
  return ["SET", ident, value];
}

function makeDel(ident) {
  return ["DEL", ident];
}

class History {
  constructor(limit) {
    this.limit = limit === undefined ? HISTORY_LIMIT : limit;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push(inverseOps) {
    if (!inverseOps || inverseOps.length === 0) {
      return;
    }
    this.frames.push(inverseOps.slice());
    while (this.frames.length > this.limit) {
      this.frames.shift();
    }
  }

  pop() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  clear() {
    this.frames = [];
  }

  replay(dataset, frame) {
    let index = frame.length - 1;
    while (index >= 0) {
      const op = frame[index];
      if (op[0] === "SET") {
        dataset.rawPut(op[1], op[2]);
      } else {
        dataset.rawRemove(op[1]);
      }
      index -= 1;
    }
    dataset.touch();
  }

  undo(dataset) {
    const frame = this.pop();
    if (frame === null) {
      return null;
    }
    this.replay(dataset, frame);
    return frame.length;
  }
}

module.exports = { HISTORY_LIMIT, makeSet, makeDel, History };
