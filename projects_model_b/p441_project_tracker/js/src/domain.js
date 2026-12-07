"use strict";

const STATUS_OPEN = "OPEN";
const STATUS_HOLD = "HOLD";
const STATUS_DONE = "DONE";
const STATUSES = [STATUS_OPEN, STATUS_HOLD, STATUS_DONE];
const STALL_LIMIT = 25;
const MAX_PROGRESS = 100;
const MAX_BUDGET = 100000000;
const MAX_DUE = 100000;
const MAX_TASKS = 100000;

function createProject(pid, title, owner, status, progress, budget, due, tasks) {
  return { pid, title, owner, status, progress, budget, due, tasks };
}

function cloneProject(project) {
  return createProject(project.pid, project.title, project.owner, project.status,
    project.progress, project.budget, project.due, project.tasks);
}

function riskOf(project) {
  const remaining = MAX_PROGRESS - project.progress;
  return Math.floor((remaining * project.budget) / 1000);
}

function renderProject(project) {
  const risk = riskOf(project);
  return "PROJECT id=" + project.pid + " owner=" + project.owner +
    " status=" + project.status + " progress=" + project.progress +
    " budget=" + project.budget + " due=" + project.due +
    " tasks=" + project.tasks + " risk=" + risk;
}

function buildProject(pid, title, owner, budget, due) {
  return createProject(pid, title, owner, STATUS_OPEN, 0, budget, due, 0);
}

function validStatus(value) {
  return STATUSES.includes(value) ? value : null;
}

function isStalled(project) {
  return project.status === STATUS_OPEN && project.progress < STALL_LIMIT;
}

module.exports = {
  STATUS_OPEN, STATUS_HOLD, STATUS_DONE, STATUSES, STALL_LIMIT, MAX_PROGRESS,
  MAX_BUDGET, MAX_DUE, MAX_TASKS, createProject, cloneProject, riskOf,
  renderProject, buildProject, validStatus, isStalled,
};
