"use strict";

const MAX_ACTIONS = 4096;

class Action {
  constructor(kind, cid, tid, prevBest, boosted) {
    this.kind = kind;
    this.cid = cid;
    this.tid = tid;
    this.prevBest = prevBest === undefined ? -1 : prevBest;
    this.boosted = boosted === undefined ? false : boosted;
  }
}

class UndoStack {
  constructor() {
    this.actions = [];
  }

  depth() {
    return this.actions.length;
  }

  record(action) {
    if (this.actions.length >= MAX_ACTIONS) {
      this.actions.shift();
    }
    this.actions.push(action);
  }

  rewind(store) {
    if (this.actions.length === 0) {
      return ["ERR EMPTY_HISTORY"];
    }
    const action = this.actions.pop();
    if (action.kind === "CAR") {
      store.dropCar(action.cid);
      return ["UNDO CAR " + action.cid];
    }
    if (action.kind === "TRACK") {
      store.dropTrack(action.tid);
      return ["UNDO TRACK " + action.tid];
    }
    return this.rewindLap(store, action);
  }

  rewindLap(store, action) {
    const lap = store.popLap();
    const car = store.findCar(action.cid);
    if (lap === null || car === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    if (car.laps > 0) {
      car.laps -= 1;
    }
    if (lap.boosted) {
      car.boosts += 1;
    }
    car.bestMs = action.prevBest;
    return ["UNDO RUN " + action.cid + " " + action.tid];
  }
}

module.exports = { Action, UndoStack, MAX_ACTIONS };
