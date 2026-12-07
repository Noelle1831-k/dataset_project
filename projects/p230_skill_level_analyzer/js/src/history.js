"use strict";

const { MAX_HISTORY } = require("./store");

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  isEmpty() {
    return this.entries.length === 0;
  }

  isFull() {
    return this.entries.length >= MAX_HISTORY;
  }

  depth() {
    return this.entries.length;
  }

  recordAdd(skill) {
    if (this.isFull()) {
      return false;
    }
    this.entries.push({ kind: "ADD", skill });
    return true;
  }

  recordUpdate(oldSkill) {
    if (this.isFull()) {
      return false;
    }
    this.entries.push({ kind: "UPDATE", skill: oldSkill });
    return true;
  }

  recordDelete(oldSkill) {
    if (this.isFull()) {
      return false;
    }
    this.entries.push({ kind: "DEL", skill: oldSkill });
    return true;
  }

  undo(store) {
    if (this.isEmpty()) {
      return null;
    }
    const entry = this.entries.pop();
    const snapshot = entry.skill;
    if (entry.kind === "ADD") {
      store.remove(snapshot.skillId);
    } else if (entry.kind === "UPDATE") {
      store.replace(snapshot);
    } else {
      store.insert(snapshot);
    }
    return [entry.kind, snapshot.skillId];
  }
}

module.exports = { History };
