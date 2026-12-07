/* Domain constants, entity factories and status invariants. */
const STATUS_ACTIVE = "active";
const STATUS_BLOCKED = "blocked";
const STATUS_DONE = "done";
const STATUS_LATE = "late";
const STATUS_ALL = "all";

function createState() {
  return { project: null, roles: {}, tasks: {} };
}

function createProject(budget, deadline) {
  return { budget, deadline, elapsed: 0, spent: 0 };
}

function createRole(name, skill, rate) {
  return { name, skill, rate, worked: 0 };
}

function createTask(tid, role, effort, priority, dep) {
  return {
    tid,
    role,
    effort,
    priority,
    dep,
    remaining: effort,
    done: false,
    doneAt: -1,
  };
}

function taskStatus(task, tasks, elapsed, deadline) {
  if (task.done) return STATUS_DONE;
  if (task.dep && (!tasks[task.dep] || !tasks[task.dep].done)) {
    return STATUS_BLOCKED;
  }
  if (elapsed >= deadline) return STATUS_LATE;
  return STATUS_ACTIVE;
}

function dependencyReady(task, tasks) {
  return task.dep === "" || tasks[task.dep].done;
}

function validStatus(value) {
  return [STATUS_ALL, STATUS_ACTIVE, STATUS_BLOCKED, STATUS_DONE,
    STATUS_LATE].includes(value);
}

module.exports = {
  STATUS_ACTIVE, STATUS_BLOCKED, STATUS_DONE, STATUS_LATE, STATUS_ALL,
  createState, createProject, createRole, createTask, taskStatus,
  dependencyReady, validStatus,
};
