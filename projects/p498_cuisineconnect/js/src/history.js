// Undo stack: records typed action frames and replays their inverse.

const { CommandError } = require("./parser");

class Frame {
  constructor(kind, target, snapshot) {
    this.kind = kind;
    this.target = target;
    this.snapshot = snapshot;
  }
}

class History {
  constructor() {
    this.frames = [];
  }

  push(kind, target, snapshot) {
    this.frames.push(new Frame(kind, target, snapshot));
    return true;
  }

  depth() {
    return this.frames.length;
  }

  peek_kind() {
    if (this.frames.length === 0) {
      return "-";
    }
    return this.frames[this.frames.length - 1].kind;
  }

  undo(store) {
    if (this.frames.length === 0) {
      throw new CommandError("EMPTY");
    }
    const frame = this.frames.pop();
    if (frame.kind === "RESTAURANT") {
      delete store.restaurants[frame.target];
    } else if (frame.kind === "DISH") {
      delete store.dishes[frame.target];
    } else if (frame.kind === "ORDER") {
      delete store.orders[frame.target];
    } else {
      if (frame.snapshot === null || !(frame.target in store.orders)) {
        throw new CommandError("STATE");
      }
      store.orders[frame.target] = frame.snapshot;
    }
    return [frame.kind, frame.target];
  }
}

module.exports = { Frame, History };
