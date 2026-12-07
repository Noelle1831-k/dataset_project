"use strict";

const { Task, MAX_TASKS } = require("./store");
const ranking = require("./ranking");

function addTask(store, tid, name, priority, duration, deadline) {
  if (store.find(tid) !== undefined) {
    return "EXISTS";
  }
  if (store.size() >= MAX_TASKS) {
    return "ARG";
  }
  const task = new Task(tid, name, priority, duration, deadline);
  if (!store.add(task)) {
    return "ARG";
  }
  return null;
}

function updateTask(store, tid, priority, duration, deadline) {
  const task = store.find(tid);
  if (task === undefined) {
    return "MISSING";
  }
  if (task.status === 2) {
    return "STATE";
  }
  task.priority = priority;
  task.duration = duration;
  task.deadline = deadline;
  task.status = 0;
  task.start = 0;
  task.finish = 0;
  return null;
}

function doneTask(store, tid, actual) {
  const task = store.find(tid);
  if (task === undefined) {
    return "MISSING";
  }
  if (task.status === 2) {
    return "STATE";
  }
  const wasScheduled = task.status === 1;
  task.status = 2;
  task.finish = wasScheduled ? task.start + actual : actual;
  return null;
}

function deleteTask(store, tid) {
  if (!store.remove(tid)) {
    return "MISSING";
  }
  return null;
}

function scheduleTasks(store, start) {
  const pending = ranking.sortTasks(store.tasks.filter((task) => task.status === 0));
  let cursor = start;
  const slots = [];
  let missed = 0;
  for (const task of pending) {
    const finish = cursor + task.duration;
    if (finish <= task.deadline) {
      task.status = 1;
      task.start = cursor;
      task.finish = finish;
      cursor = finish;
      slots.push(task);
    } else {
      missed += 1;
    }
  }
  return { slots, missed, cursor };
}

module.exports = { addTask, updateTask, doneTask, deleteTask, scheduleTasks };
