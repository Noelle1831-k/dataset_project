"use strict";

const TASK_CAP = 8192;
const PROJECT_CAP = 2048;

const tasks = [];
const projects = [];

function reset() {
  tasks.length = 0;
  projects.length = 0;
}

function newTask(tid, project, pri, est, assignee) {
  return {
    id: tid,
    project: project,
    pri: pri,
    est: est,
    act: 0,
    status: "TODO",
    assignee: assignee,
    revs: 0,
  };
}

function findIndex(tid) {
  let idx = 0;
  while (idx < tasks.length) {
    if (tasks[idx].id === tid) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function find(tid) {
  const idx = findIndex(tid);
  if (idx < 0) {
    return null;
  }
  return tasks[idx];
}

function projectExists(name) {
  for (let idx = 0; idx < projects.length; idx += 1) {
    if (projects[idx] === name) {
      return true;
    }
  }
  return false;
}

function touchProject(name) {
  if (!projectExists(name) && projects.length < PROJECT_CAP) {
    projects.push(name);
  }
}

function insertTask(rec) {
  if (tasks.length >= TASK_CAP) {
    return false;
  }
  tasks.push(rec);
  touchProject(rec.project);
  return true;
}

function restoreTask(rec) {
  if (tasks.length >= TASK_CAP || findIndex(rec.id) >= 0) {
    return false;
  }
  tasks.push(Object.assign({}, rec));
  touchProject(rec.project);
  return true;
}

function replaceAt(idx, rec) {
  if (idx < 0 || idx >= tasks.length) {
    return false;
  }
  tasks[idx] = Object.assign({}, rec);
  return true;
}

function removeAt(idx) {
  if (idx < 0 || idx >= tasks.length) {
    return false;
  }
  tasks.splice(idx, 1);
  return true;
}

function removeById(tid) {
  return removeAt(findIndex(tid));
}

function totalTasks() {
  return tasks.length;
}

function projectTotal(name) {
  let count = 0;
  for (let idx = 0; idx < tasks.length; idx += 1) {
    if (tasks[idx].project === name) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  TASK_CAP,
  PROJECT_CAP,
  tasks,
  projects,
  reset,
  newTask,
  findIndex,
  find,
  projectExists,
  touchProject,
  insertTask,
  restoreTask,
  replaceAt,
  removeAt,
  removeById,
  totalTasks,
  projectTotal,
};
