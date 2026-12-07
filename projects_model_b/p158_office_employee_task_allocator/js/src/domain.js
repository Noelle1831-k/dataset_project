"use strict";

const STATUS = Object.freeze({
  OPEN: "OPEN",
  ACTIVE: "ACTIVE",
  COMPLETE: "COMPLETE",
});

const LIMITS = Object.freeze({
  SKILL_MIN: 0,
  SKILL_MAX: 100,
  CAPACITY_MIN: 0,
  CAPACITY_MAX: 80,
  EFFORT_MIN: 1,
  EFFORT_MAX: 40,
  PRIORITY_MIN: 1,
  PRIORITY_MAX: 5,
  PROGRESS_MAX: 100,
});

function createEmployee(ident, name, skill, capacity) {
  return { ident, name, skill, capacity, load: 0, tasks: 0 };
}

function createTask(ident, title, skill, effort, priority) {
  return {
    ident,
    title,
    skill,
    effort,
    priority,
    progress: 0,
    status: STATUS.OPEN,
    owner: null,
  };
}

function capacityLeft(employee) {
  return employee.capacity - employee.load;
}

function isOpen(task) {
  return task.status === STATUS.OPEN;
}

function isActive(task) {
  return task.status === STATUS.ACTIVE;
}

function isComplete(task) {
  return task.status === STATUS.COMPLETE;
}

function eligibility(employee, task) {
  if (employee.skill < task.skill) {
    return "SKILL";
  }
  if (employee.load + task.effort > employee.capacity) {
    return "CAPACITY";
  }
  return null;
}

function bind(employee, task) {
  task.owner = employee.ident;
  task.status = STATUS.ACTIVE;
  employee.load += task.effort;
  employee.tasks += 1;
}

function release(employee, task) {
  task.owner = null;
  task.status = STATUS.OPEN;
  employee.load -= task.effort;
  if (employee.load < 0) {
    employee.load = 0;
  }
  if (employee.tasks > 0) {
    employee.tasks -= 1;
  }
}

function advance(task, delta) {
  task.progress = Math.min(LIMITS.PROGRESS_MAX, task.progress + delta);
  if (task.progress >= LIMITS.PROGRESS_MAX) {
    task.status = STATUS.COMPLETE;
  }
  return task.status;
}

module.exports = {
  STATUS,
  LIMITS,
  createEmployee,
  createTask,
  capacityLeft,
  isOpen,
  isActive,
  isComplete,
  eligibility,
  bind,
  release,
  advance,
};
