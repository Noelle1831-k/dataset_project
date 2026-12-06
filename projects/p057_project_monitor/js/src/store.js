"use strict";

const MAX_PROJECTS = 200;
const MAX_HISTORY = 256;
const PROGRESS_MAX = 1000;
const PROGRESS_PER_UNIT = 3;
const SPEND_PER_UNIT = 2;

const STATUS_ACTIVE = 0;
const STATUS_DONE = 1;
const STATUS_LATE = 2;
const STATUS_NAMES = ["ACTIVE", "DONE", "LATE"];

function makeProject(id, cost, deadline, priority) {
  return {
    id: id,
    cost: cost,
    deadline: deadline,
    priority: priority,
    units: 0,
    progress: 0,
    spent: 0,
    status: STATUS_ACTIVE,
    active: true
  };
}

class State {
  constructor() {
    this.orgBudget = 0;
    this.tick = 0;
    this.budgetUsed = 0;
    this.initialized = false;
    this.projects = [];
    this.history = [];
  }

  reset(orgBudget) {
    this.orgBudget = orgBudget;
    this.tick = 0;
    this.budgetUsed = 0;
    this.initialized = true;
    this.projects = [];
    this.history = [];
  }

  find(id) {
    for (let i = 0; i < this.projects.length; i += 1) {
      const proj = this.projects[i];
      if (proj.active && proj.id === id) {
        return proj;
      }
    }
    return null;
  }

  liveCount() {
    let count = 0;
    for (let i = 0; i < this.projects.length; i += 1) {
      if (this.projects[i].active) {
        count += 1;
      }
    }
    return count;
  }

  slotsFree() {
    return this.projects.length < MAX_PROJECTS;
  }
}

function snapshot(state) {
  const projects = state.projects.map((proj) => Object.assign({}, proj));
  return {
    tick: state.tick,
    budgetUsed: state.budgetUsed,
    projects: projects
  };
}

function restore(state, snap) {
  state.tick = snap.tick;
  state.budgetUsed = snap.budgetUsed;
  state.projects = snap.projects.map((proj) => Object.assign({}, proj));
}

module.exports = {
  State: State,
  makeProject: makeProject,
  snapshot: snapshot,
  restore: restore,
  MAX_PROJECTS: MAX_PROJECTS,
  MAX_HISTORY: MAX_HISTORY,
  PROGRESS_MAX: PROGRESS_MAX,
  PROGRESS_PER_UNIT: PROGRESS_PER_UNIT,
  SPEND_PER_UNIT: SPEND_PER_UNIT,
  STATUS_ACTIVE: STATUS_ACTIVE,
  STATUS_DONE: STATUS_DONE,
  STATUS_LATE: STATUS_LATE,
  STATUS_NAMES: STATUS_NAMES
};
