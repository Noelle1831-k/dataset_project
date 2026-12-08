"use strict";

const { decodeId, decodeDeps, decodeFlag, decodeInt } = require("./lexer");

const ERR = {
  SYNTAX: "SYNTAX", COMMAND: "COMMAND", ARG: "ARG", NOT_FOUND: "NOT_FOUND",
  CONFLICT: "CONFLICT", CYCLE: "CYCLE", LIMIT: "LIMIT"
};
const MAX_TASKS = 64;
const MAX_DEPS = 8;
const DUR_MIN = 1, DUR_MAX = 480, PRIO_MIN = 1, PRIO_MAX = 5, DUE_MAX = 100000, LIMIT_MAX = 1000;
const TASK_FIELDS = ["id", "dur", "prio", "due", "deps", "done"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createTask(ident, dur, prio, due, deps = [], done = 0) {
  return { ident, dur, prio, due, deps: deps.slice(), done };
}

function cloneTask(task) {
  return createTask(task.ident, task.dur, task.prio, task.due, task.deps, task.done);
}

function requireFields(values, allowed) {
  for (const key of Object.keys(values)) {
    if (!allowed.includes(key)) throw new DomainError(ERR.ARG);
  }
  if (!Object.prototype.hasOwnProperty.call(values, "id")) throw new DomainError(ERR.ARG);
}

function buildTask(values) {
  requireFields(values, TASK_FIELDS);
  const ident = decodeId(values.id);
  const dur = decodeInt(values.dur, DUR_MIN, DUR_MAX);
  const prio = decodeInt(values.prio, PRIO_MIN, PRIO_MAX);
  const due = decodeInt(values.due, 0, DUE_MAX);
  const deps = Object.prototype.hasOwnProperty.call(values, "deps") ? decodeDeps(values.deps) : [];
  const done = Object.prototype.hasOwnProperty.call(values, "done") ? decodeFlag(values.done) : 0;
  if ([ident, dur, prio, due, deps, done].some((v) => v === null)) {
    throw new DomainError(ERR.ARG);
  }
  if (deps.length > MAX_DEPS) throw new DomainError(ERR.ARG);
  return createTask(ident, dur, prio, due, deps, done);
}

function applyUpdate(task, values) {
  requireFields(values, TASK_FIELDS);
  const keys = Object.keys(values).filter((key) => key !== "id");
  if (keys.length === 0) throw new DomainError(ERR.ARG);
  const result = cloneTask(task);
  if (keys.includes("dur")) result.dur = decodeInt(values.dur, DUR_MIN, DUR_MAX);
  if (keys.includes("prio")) result.prio = decodeInt(values.prio, PRIO_MIN, PRIO_MAX);
  if (keys.includes("due")) result.due = decodeInt(values.due, 0, DUE_MAX);
  if (keys.includes("done")) result.done = decodeFlag(values.done);
  if (keys.includes("deps")) result.deps = decodeDeps(values.deps);
  if ([result.dur, result.prio, result.due, result.done, result.deps].some((v) => v === null)) {
    throw new DomainError(ERR.ARG);
  }
  if (result.deps.length > MAX_DEPS || result.deps.includes(result.ident)) {
    throw new DomainError(ERR.ARG);
  }
  return result;
}

module.exports = {
  ERR, MAX_TASKS, MAX_DEPS, DUR_MIN, DUR_MAX, PRIO_MIN, PRIO_MAX, DUE_MAX, LIMIT_MAX,
  DomainError, createTask, cloneTask, buildTask, applyUpdate
};
