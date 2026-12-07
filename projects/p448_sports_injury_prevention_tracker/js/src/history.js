"use strict";

// Undo stack recording one inverse payload per successful mutation.
const { MAX_HISTORY } = require("./store");

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    this.entries.push(entry);
    while (this.entries.length > MAX_HISTORY) {
      this.entries.shift();
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

function undo(store, history) {
  const entry = history.pop();
  if (entry === null) {
    return null;
  }
  const kind = entry.kind;
  if (kind === "ATHLETE") {
    store.removeAthlete(entry.aid);
  } else if (kind === "EXERCISE") {
    store.removeExercise(entry.eid);
  } else if (kind === "INJURY") {
    store.removeInjury(entry.iid);
  } else if (kind === "PROGRESS") {
    const record = store.getInjury(entry.iid);
    if (record !== undefined) {
      record.recovery = entry.recovery;
    }
  } else if (kind === "ROUTINE") {
    const athlete = store.getAthlete(entry.aid);
    if (athlete !== undefined) {
      athlete.planSecs = entry.planSecs;
      athlete.planValue = entry.planValue;
    }
  }
  return kind;
}

module.exports = { History, undo };
