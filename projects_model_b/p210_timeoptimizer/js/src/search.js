"use strict";

const { DomainError, ERR, DUE_MAX, LIMIT_MAX } = require("./domain");
const { decodeInt } = require("./lexer");

function parseFilter(values) {
  const allowed = ["status", "min_prio", "max_due", "sort", "limit"];
  for (const key of Object.keys(values)) {
    if (!allowed.includes(key)) throw new DomainError(ERR.ARG);
  }
  const status = values.status === undefined ? "any" : values.status;
  if (!["any", "pending", "done"].includes(status)) throw new DomainError(ERR.ARG);
  const minPrio = decodeInt(values.min_prio === undefined ? "1" : values.min_prio, 1, 5);
  const maxDue = decodeInt(values.max_due === undefined ? String(DUE_MAX) : values.max_due, 0, DUE_MAX);
  const limit = decodeInt(values.limit === undefined ? String(LIMIT_MAX) : values.limit, 0, LIMIT_MAX);
  const sort = values.sort === undefined ? "id" : values.sort;
  if ([minPrio, maxDue, limit].some((v) => v === null) || !["id", "prio", "due", "dur"].includes(sort)) {
    throw new DomainError(ERR.ARG);
  }
  return { status, minPrio, maxDue, limit, sort };
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function taskComparator(mode) {
  return (left, right) => {
    if (mode === "prio" && left.prio !== right.prio) return right.prio - left.prio;
    if (mode === "due" && left.due !== right.due) return left.due - right.due;
    if (mode === "dur" && left.dur !== right.dur) return left.dur - right.dur;
    if (mode === "prio" && left.due !== right.due) return left.due - right.due;
    if (mode === "due" && left.prio !== right.prio) return right.prio - left.prio;
    if (mode === "dur" && left.prio !== right.prio) return right.prio - left.prio;
    if (mode === "prio" && left.dur !== right.dur) return left.dur - right.dur;
    if (mode === "due" && left.dur !== right.dur) return left.dur - right.dur;
    if (mode === "dur" && left.due !== right.due) return left.due - right.due;
    return compareText(left.ident, right.ident);
  };
}

function filterTasks(tasks, values) {
  const filter = parseFilter(values);
  const selected = tasks.filter((task) => {
    if (filter.status === "pending" && task.done) return false;
    if (filter.status === "done" && !task.done) return false;
    return task.prio >= filter.minPrio && task.due <= filter.maxDue;
  });
  selected.sort(taskComparator(filter.sort));
  return selected.slice(0, filter.limit);
}

function planPending(tasks) {
  const doneIds = new Set(tasks.filter((task) => task.done).map((task) => task.ident));
  const pending = new Map(tasks.filter((task) => !task.done).map((task) => [task.ident, task]));
  const scheduled = new Set();
  const order = [];
  let makespan = 0;
  let late = 0;
  let totalLate = 0;
  while (pending.size > 0) {
    const ready = Array.from(pending.values()).filter((task) =>
      task.deps.every((dep) => doneIds.has(dep) || scheduled.has(dep)));
    if (ready.length === 0) throw new DomainError(ERR.ARG);
    ready.sort(taskComparator("prio"));
    const task = ready[0];
    pending.delete(task.ident);
    scheduled.add(task.ident);
    order.push(task.ident);
    makespan += task.dur;
    if (makespan > task.due) {
      late += 1;
      totalLate += makespan - task.due;
    }
  }
  return { count: order.length, makespan, late, totalLate, order };
}

module.exports = { parseFilter, filterTasks, planPending };
