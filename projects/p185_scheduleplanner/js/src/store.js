"use strict";

const MAX_TASKS = 256;
const STATUS_PENDING = 0;
const STATUS_PLANNED = 1;
const STATUS_DONE = 2;

function makeTask(id, dur, prio, deadline) {
  return {
    id: id,
    dur: dur,
    prio: prio,
    deadline: deadline,
    status: STATUS_PENDING,
    start: -1,
    end: -1,
    progress: 0,
  };
}

function newStore() {
  return { tasks: [], hist: [] };
}

function findIndex(state, id) {
  const tasks = state.tasks;
  let index = 0;
  while (index < tasks.length) {
    if (tasks[index].id === id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function count(state) {
  return state.tasks.length;
}

function at(state, index) {
  return state.tasks[index];
}

function appendTask(state, task) {
  if (state.tasks.length >= MAX_TASKS) {
    return -1;
  }
  state.tasks.push(task);
  return state.tasks.length - 1;
}

function removeAt(state, index) {
  const tasks = state.tasks;
  let pos = index;
  while (pos + 1 < tasks.length) {
    tasks[pos] = tasks[pos + 1];
    pos += 1;
  }
  tasks.pop();
  return true;
}

function cloneTask(task) {
  return Object.assign({}, task);
}

function snapshot(state) {
  const copies = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    copies.push(cloneTask(state.tasks[i]));
  }
  return copies;
}

function restore(state, snap) {
  const copies = [];
  for (let i = 0; i < snap.length; i += 1) {
    copies.push(cloneTask(snap[i]));
  }
  state.tasks = copies;
}

module.exports = {
  MAX_TASKS,
  STATUS_PENDING,
  STATUS_PLANNED,
  STATUS_DONE,
  makeTask,
  newStore,
  findIndex,
  count,
  at,
  appendTask,
  removeAt,
  cloneTask,
  snapshot,
  restore,
};
