'use strict';

const UNDO_LIMIT = 64;
const ADD_FIELDS = ['prio', 'deadline', 'start', 'dur'];
const FIELD_LIMITS = {
  prio: [1, 5],
  deadline: [0, 100000],
  start: [0, 100000],
  dur: [1, 100000],
  done: [0, 100000],
};

function newState() {
  return {
    tasks: new Map(),
    habits: new Map(),
    undo: [],
    redo: [],
  };
}

function taskStatus(task) {
  return task.done >= task.dur ? 'DONE' : 'OPEN';
}

function remaining(task) {
  const left = task.dur - task.done;
  return left < 0 ? 0 : left;
}

function makeTask(prio, deadline, start, dur) {
  return { prio, deadline, start, dur, done: 0 };
}

function findTask(state, taskId) {
  const task = state.tasks.get(taskId);
  if (task === undefined) {
    return null;
  }
  return task;
}

function habitEntry(state, name) {
  let entry = state.habits.get(name);
  if (entry === undefined) {
    entry = { count: 0, streak: 0, best: 0 };
    state.habits.set(name, entry);
  }
  return entry;
}

function cloneState(state) {
  const tasks = new Map();
  for (const [taskId, task] of state.tasks) {
    tasks.set(taskId, Object.assign({}, task));
  }
  const habits = new Map();
  for (const [name, habit] of state.habits) {
    habits.set(name, Object.assign({}, habit));
  }
  return { tasks, habits };
}

function restoreState(state, snapshot) {
  state.tasks = snapshot.tasks;
  state.habits = snapshot.habits;
}

module.exports = {
  UNDO_LIMIT,
  ADD_FIELDS,
  FIELD_LIMITS,
  newState,
  taskStatus,
  remaining,
  makeTask,
  findTask,
  habitEntry,
  cloneState,
  restoreState,
};
