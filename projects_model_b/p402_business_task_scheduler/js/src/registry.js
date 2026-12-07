"use strict";

const domain = require("./domain");

function createRegistry() {
  const tasks = Object.create(null);
  const owners = Object.create(null);

  function bucketFor(owner) {
    if (!owners[owner]) {
      owners[owner] = new Set();
    }
    return owners[owner];
  }

  function add(task) {
    if (tasks[task.id]) {
      return false;
    }
    tasks[task.id] = task;
    bucketFor(task.owner).add(task.id);
    return true;
  }

  function get(taskId) {
    return tasks[taskId] || null;
  }

  function allTasks() {
    return Object.keys(tasks).map((taskId) => tasks[taskId]);
  }

  function ownerIds(owner) {
    return owners[owner] || new Set();
  }

  function ownerNames() {
    return Object.keys(owners).sort();
  }

  function reindex(taskId, oldOwner) {
    const oldBucket = owners[oldOwner];
    if (oldBucket) {
      oldBucket.delete(taskId);
      if (oldBucket.size === 0) {
        delete owners[oldOwner];
      }
    }
    bucketFor(tasks[taskId].owner).add(taskId);
  }

  function countStatus() {
    const counts = { PENDING: 0, ACTIVE: 0, DONE: 0 };
    for (const task of allTasks()) {
      counts[domain.taskStatus(task)] += 1;
    }
    return counts;
  }

  function snapshot() {
    const state = Object.create(null);
    for (const task of allTasks()) {
      state[task.id] = domain.taskToState(task);
    }
    return state;
  }

  function restore(state) {
    for (const key of Object.keys(tasks)) delete tasks[key];
    for (const key of Object.keys(owners)) delete owners[key];
    const ids = Object.keys(state).sort();
    for (const id of ids) {
      add(domain.taskFromState(state[id]));
    }
  }

  function revision() {
    return Object.keys(tasks).length;
  }

  return { tasks, owners, add, get, allTasks, ownerIds, ownerNames, reindex, countStatus, snapshot, restore, revision };
}

module.exports = { createRegistry };
