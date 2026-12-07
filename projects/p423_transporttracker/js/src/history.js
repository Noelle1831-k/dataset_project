"use strict";

const HISTORY_LIMIT = 32;
const ACTIONS = ["ADD", "UPDATE", "DEL"];

class History {
  constructor(limit = HISTORY_LIMIT) {
    this.entries = [];
    this.limit = limit;
  }

  depth() {
    return this.entries.length;
  }

  clear() {
    this.entries = [];
  }

  record(action, vehicle) {
    if (!ACTIONS.includes(action)) {
      return false;
    }
    const snapshot = vehicle === null ? null : { ...vehicle };
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push({ action, vehicle: snapshot });
    return true;
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "ERR EMPTY_HISTORY";
    }
    const entry = this.entries.pop();
    const action = entry.action;
    const vehicle = entry.vehicle;
    if (action === "ADD") {
      store.remove(vehicle.id);
      return "OK UNDO ADD " + vehicle.id;
    }
    if (action === "UPDATE") {
      store.replace(vehicle);
      return "OK UNDO UPDATE " + vehicle.id;
    }
    if (action === "DEL") {
      if (!store.add(vehicle)) {
        return "ERR CAPACITY";
      }
      return "OK UNDO DEL " + vehicle.id;
    }
    return "ERR EMPTY_HISTORY";
  }
}

module.exports = { HISTORY_LIMIT, History };
