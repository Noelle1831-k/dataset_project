/* Task objects, status derivation and schedule invariants. */
const lexer = require("./lexer");

const DAY_MINUTES = 1440;
const MAX_DAY = 3650;
const MAX_MINUTES = 3660 * DAY_MINUTES;
const STATUS_OPEN = "open";
const STATUS_PLANNED = "planned";
const STATUS_DONE = "done";
const STATUSES = [STATUS_OPEN, STATUS_PLANNED, STATUS_DONE];

function taskStatus(task) {
  if (task.spent >= task.est) return STATUS_DONE;
  if (task.length > 0) return STATUS_PLANNED;
  return STATUS_OPEN;
}

function taskRemaining(task) {
  return task.est - task.spent;
}

function cloneTask(task) {
  return { id: task.id, title: task.title, priority: task.priority, est: task.est,
    deadline: task.deadline, spent: task.spent, start: task.start, length: task.length };
}

function buildTask(fields) {
  if (!lexer.validName(fields.id, lexer.MAX_ID_LEN)) return null;
  if (!lexer.validName(fields.title, lexer.MAX_TITLE_LEN)) return null;
  const priority = lexer.decodeInt(fields.priority, 1, 5);
  const est = lexer.decodeInt(fields.est, 1, 1440);
  const deadline = lexer.decodeInt(fields.deadline, 0, MAX_DAY);
  if (priority === null || est === null || deadline === null) return null;
  return { id: fields.id, title: fields.title, priority, est, deadline,
    spent: 0, start: 0, length: 0 };
}

function deadlineLimit(task) {
  return (task.deadline + 1) * DAY_MINUTES;
}

module.exports = { DAY_MINUTES, MAX_DAY, MAX_MINUTES, STATUS_OPEN, STATUS_PLANNED,
  STATUS_DONE, STATUSES, taskStatus, taskRemaining, cloneTask, buildTask, deadlineLimit };
