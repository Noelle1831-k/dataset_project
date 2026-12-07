"use strict";

const { CommandError } = require("./parser");

class History {
  constructor() {
    this.snapshots = [];
    this.limit = 64;
  }

  makeSnapshot(state, label) {
    return {
      capacity: state.capacity,
      budget: state.budget,
      week: state.week,
      employees: state.employees.map((employee) => employee.clone()),
      label,
    };
  }

  push(snapshot) {
    this.snapshots.push(snapshot);
    if (this.snapshots.length > this.limit) {
      this.snapshots.shift();
    }
    return this.snapshots.length;
  }

  capture(state, label) {
    return this.push(this.makeSnapshot(state, label));
  }

  restore(state) {
    if (this.snapshots.length === 0) {
      throw new CommandError("EMPTY");
    }
    const snapshot = this.snapshots.pop();
    state.capacity = snapshot.capacity;
    state.budget = snapshot.budget;
    state.week = snapshot.week;
    state.ready = true;
    state.employees = snapshot.employees.map((employee) => employee.clone());
    return snapshot.label;
  }

  reset() {
    this.snapshots = [];
  }
}

module.exports = { History };
