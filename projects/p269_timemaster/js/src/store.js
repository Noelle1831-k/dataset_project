"use strict";

const ACTIVE = "ACTIVE";
const DONE = "DONE";
const MISSED = "MISSED";

function newState(capacity) {
  return { capacity: capacity, day: 1, score: 0, used: 0, tasks: [] };
}

function findTask(state, id) {
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (state.tasks[i].id === id) {
      return state.tasks[i];
    }
  }
  return null;
}

function makeTask(id, prio, minutes, deadline, tag) {
  return {
    id: id,
    prio: prio,
    minutes: minutes,
    deadline: deadline,
    tag: tag,
    spent: 0,
    rem: minutes,
    state: ACTIVE,
  };
}

function copyTask(task) {
  return {
    id: task.id,
    prio: task.prio,
    minutes: task.minutes,
    deadline: task.deadline,
    tag: task.tag,
    spent: task.spent,
    rem: task.rem,
    state: task.state,
  };
}

function snapshot(state) {
  const tasks = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    tasks.push(copyTask(state.tasks[i]));
  }
  return {
    capacity: state.capacity,
    day: state.day,
    score: state.score,
    used: state.used,
    tasks: tasks,
  };
}

function restore(state, saved) {
  state.capacity = saved.capacity;
  state.day = saved.day;
  state.score = saved.score;
  state.used = saved.used;
  const tasks = [];
  for (let i = 0; i < saved.tasks.length; i += 1) {
    tasks.push(copyTask(saved.tasks[i]));
  }
  state.tasks = tasks;
}

function activeTasks(state) {
  const out = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (state.tasks[i].state === ACTIVE) {
      out.push(state.tasks[i]);
    }
  }
  return out;
}

function countState(state, wanted) {
  let total = 0;
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (state.tasks[i].state === wanted) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  ACTIVE,
  DONE,
  MISSED,
  newState,
  findTask,
  makeTask,
  snapshot,
  restore,
  activeTasks,
  countState,
};
