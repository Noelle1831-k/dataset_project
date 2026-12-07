"use strict";

class Action {
  constructor(op, trackId, before) {
    this.op = op;
    this.trackId = trackId;
    this.before = before;
  }
}

class History {
  constructor(limit = 10000) {
    this.limit = limit;
    this.stack = [];
  }

  record(op, trackId, before) {
    this.stack.push(new Action(op, trackId, before));
    if (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  depth() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const action = this.stack.pop();
    if (action.op === "ADD") {
      store.remove(action.trackId);
    } else if (action.op === "DEL") {
      store.add(action.before);
    } else {
      const current = store.get(action.trackId);
      if (current === null) {
        store.add(action.before);
      } else {
        current.bpm = action.before.bpm;
        current.energy = action.before.energy;
        current.acoustic = action.before.acoustic;
        current.valence = action.before.valence;
        current.duration = action.before.duration;
      }
    }
    return [action.op, action.trackId];
  }
}

module.exports = { Action, History };
