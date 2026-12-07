"use strict";

const PENDING = "PENDING";
const ACTIVE = "ACTIVE";
const DONE = "DONE";
const LIMITS = { priority: [1, 5], effort: [15, 480], due: [1, 365], progress: [0, 100] };

function statusFor(progress) {
  if (progress === 0) {
    return PENDING;
  }
  if (progress >= 100) {
    return DONE;
  }
  return ACTIVE;
}

function createTask(id, owner, priority, effort, due, progress = 0) {
  return { id, owner, priority, effort, due, progress };
}

function taskStatus(task) {
  return statusFor(task.progress);
}

function cloneTask(task) {
  return createTask(task.id, task.owner, task.priority, task.effort, task.due, task.progress);
}

function taskToState(task) {
  return {
    id: task.id,
    owner: task.owner,
    priority: task.priority,
    effort: task.effort,
    due: task.due,
    progress: task.progress,
  };
}

function taskFromState(state) {
  return createTask(state.id, state.owner, state.priority, state.effort, state.due, state.progress);
}

function invariantsHold(task) {
  if (!task.id || task.id.length > 16 || !task.owner || task.owner.length > 12) {
    return false;
  }
  for (const field of ["priority", "effort", "due", "progress"]) {
    const [low, high] = LIMITS[field];
    if (!Number.isInteger(task[field]) || task[field] < low || task[field] > high) {
      return false;
    }
  }
  return true;
}

function makeTask(id, owner, priority, effort, due) {
  const task = createTask(id, owner, priority, effort, due, 0);
  if (!invariantsHold(task)) {
    throw new Error("invalid task");
  }
  return task;
}

function updateTask(task, changes) {
  const candidate = cloneTask(task);
  if ("priority" in changes) candidate.priority = changes.priority;
  if ("effort" in changes) candidate.effort = changes.effort;
  if ("due" in changes) candidate.due = changes.due;
  if ("progress" in changes) candidate.progress = changes.progress;
  if (!invariantsHold(candidate)) {
    throw new Error("invalid update");
  }
  return candidate;
}

function validChanges(changes) {
  const keys = Object.keys(changes);
  if (keys.length === 0) {
    return false;
  }
  for (const key of keys) {
    if (!["priority", "effort", "due", "progress"].includes(key)) {
      return false;
    }
  }
  return true;
}

module.exports = {
  PENDING, ACTIVE, DONE, statusFor, taskStatus, createTask, cloneTask, taskToState,
  taskFromState, invariantsHold, makeTask, updateTask, validChanges,
};
