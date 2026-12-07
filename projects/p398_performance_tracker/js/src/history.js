"use strict";

class Action {
  constructor(kind, athleteId, metric = null, oldValue = null, snapshot = null) {
    this.kind = kind;
    this.athleteId = athleteId;
    this.metric = metric;
    this.oldValue = oldValue;
    this.snapshot = snapshot;
  }
}

class History {
  constructor() {
    this.actions = [];
  }

  record(kind, athleteId, metric = null, oldValue = null, snapshot = null) {
    this.actions.push(new Action(kind, athleteId, metric, oldValue, snapshot));
  }

  pop() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }

  isEmpty() {
    return this.actions.length === 0;
  }

  size() {
    return this.actions.length;
  }
}

module.exports = { Action, History };
