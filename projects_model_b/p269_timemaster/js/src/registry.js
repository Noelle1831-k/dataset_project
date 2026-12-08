"use strict";

const { PENDING, ACTIVE, taskStatus } = require("./domain");

function createRegistry() {
  const state = {
    budget: 0, initialized: false, seq: 0, tasks: [],
  };

  function reset(budget) {
    state.budget = budget;
    state.initialized = true;
    state.seq = 0;
    state.tasks = [];
  }

  function find(tid) {
    for (let index = 0; index < state.tasks.length; index += 1) {
      if (state.tasks[index].tid === tid) return state.tasks[index];
    }
    return undefined;
  }

  function add(task) {
    state.tasks.push(task);
  }

  function remove(task) {
    const index = state.tasks.indexOf(task);
    if (index >= 0) state.tasks.splice(index, 1);
    return index;
  }

  function insert(index, task) {
    const where = index < 0 || index > state.tasks.length
      ? state.tasks.length : index;
    state.tasks.splice(where, 0, task);
  }

  function totals() {
    let pending = 0;
    let active = 0;
    let done = 0;
    let planned = 0;
    let used = 0;
    state.tasks.forEach((task) => {
      const status = taskStatus(task);
      if (status === PENDING) pending += 1;
      else if (status === ACTIVE) active += 1;
      else done += 1;
      planned += task.duration;
      used += task.progress;
    });
    return { pending, active, done, planned, used };
  }

  function byStatus(status) {
    if (status === undefined) return state.tasks.slice();
    return state.tasks.filter((task) => taskStatus(task) === status);
  }

  return {
    state, reset, find, add, remove, insert, totals, byStatus,
    get budget() { return state.budget; },
    get initialized() { return state.initialized; },
    get seq() { return state.seq; },
    advanceSeq() { state.seq += 1; },
    count() { return state.tasks.length; },
  };
}

module.exports = { createRegistry };
