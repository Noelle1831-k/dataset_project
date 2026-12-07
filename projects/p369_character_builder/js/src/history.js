"use strict";

const { Character } = require("./store");

class History {
  constructor() {
    this.frames = [];
    this.depth = 0;
  }

  clear() {
    this.frames = [];
    this.depth = 0;
    return this;
  }

  push(frame) {
    this.frames.push(frame);
    this.depth = this.frames.length;
    return this.depth;
  }

  empty() {
    return this.frames.length === 0;
  }

  pop() {
    if (this.empty()) {
      return null;
    }
    const frame = this.frames.pop();
    this.depth = this.frames.length;
    return frame;
  }

  undo(store) {
    const frame = this.pop();
    if (frame === null) {
      return null;
    }
    const op = frame[0];
    const cid = frame[1];
    const extra = frame[2];
    if (op === "CREATE") {
      store.remove(cid);
      return op;
    }
    if (op === "DEL") {
      const pos = extra[0];
      const snap = extra[1];
      const ch = new Character(snap[0], snap[1], snap[2], snap[3]);
      ch.restore(snap);
      store.insertAt(pos, ch);
      return op;
    }
    const ch = store.lookup(cid);
    if (ch === null) {
      return op;
    }
    if (op === "SET") {
      ch[extra[0]] = extra[1];
      return op;
    }
    if (op === "EQUIP") {
      for (let i = 0; i < ch.equipped.length; i += 1) {
        if (ch.equipped[i] === extra) {
          ch.equipped.splice(i, 1);
          break;
        }
      }
      return op;
    }
    if (op === "LEVELUP") {
      ch.level = ch.level - extra;
      store.points = store.points + extra * 3;
      return op;
    }
    return op;
  }
}

module.exports = { History };
