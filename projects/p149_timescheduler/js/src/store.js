"use strict";

const CAPACITY = 500;
const HISTORY_LIMIT = 50;

function newTask(id, name, priority, duration, deadline) {
  return {
    id: id,
    name: name,
    priority: priority,
    duration: duration,
    deadline: deadline,
    status: 0,
    start: -1,
    end: -1,
  };
}

function createState() {
  return {
    tasks: [],
    history: [],
    lastStart: 0,
    lastEnd: 0,
    lastUsed: 0,
    hasPlan: false,
  };
}

function findIndex(state, id) {
  let index = 0;
  while (index < state.tasks.length) {
    if (state.tasks[index].id === id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function findTask(state, id) {
  const index = findIndex(state, id);
  if (index < 0) {
    return null;
  }
  return state.tasks[index];
}

function insertTask(state, task) {
  if (state.tasks.length >= CAPACITY) {
    return false;
  }
  state.tasks.push(task);
  return true;
}

function removeTask(state, id) {
  const index = findIndex(state, id);
  if (index < 0) {
    return null;
  }
  return state.tasks.splice(index, 1)[0];
}

function clearSchedule(state) {
  for (let index = 0; index < state.tasks.length; index += 1) {
    state.tasks[index].start = -1;
    state.tasks[index].end = -1;
  }
}

function cloneTask(task) {
  return {
    id: task.id,
    name: task.name,
    priority: task.priority,
    duration: task.duration,
    deadline: task.deadline,
    status: task.status,
    start: task.start,
    end: task.end,
  };
}

function cloneState(state) {
  return {
    tasks: state.tasks.map(cloneTask),
    history: [],
    lastStart: state.lastStart,
    lastEnd: state.lastEnd,
    lastUsed: state.lastUsed,
    hasPlan: state.hasPlan,
  };
}

function restoreState(state, snapshot) {
  state.tasks = snapshot.tasks;
  state.lastStart = snapshot.lastStart;
  state.lastEnd = snapshot.lastEnd;
  state.lastUsed = snapshot.lastUsed;
  state.hasPlan = snapshot.hasPlan;
}

module.exports = {
  CAPACITY: CAPACITY,
  HISTORY_LIMIT: HISTORY_LIMIT,
  newTask: newTask,
  createState: createState,
  findIndex: findIndex,
  findTask: findTask,
  insertTask: insertTask,
  removeTask: removeTask,
  clearSchedule: clearSchedule,
  cloneTask: cloneTask,
  cloneState: cloneState,
  restoreState: restoreState,
};
