"use strict";

const { ACTIVE, DONE, PENDING, effectiveDeadline, taskScore, taskStatus } =
  require("./domain");
const { decodeInt, requireKeys } = require("./lexer");

const STATUSES = [PENDING, ACTIVE, DONE];
const SORTS = ["id", "deadline", "priority", "score"];

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function compareTasks(left, right, mode) {
  if (mode === "id") return compareText(left.tid, right.tid);
  if (mode === "deadline") {
    return effectiveDeadline(left) - effectiveDeadline(right) ||
      right.priority - left.priority ||
      taskScore(right) - taskScore(left) ||
      compareText(left.tid, right.tid);
  }
  if (mode === "priority") {
    return right.priority - left.priority ||
      taskScore(right) - taskScore(left) ||
      effectiveDeadline(left) - effectiveDeadline(right) ||
      compareText(left.tid, right.tid);
  }
  return taskScore(right) - taskScore(left) ||
    right.priority - left.priority ||
    effectiveDeadline(left) - effectiveDeadline(right) ||
    compareText(left.tid, right.tid);
}

function filterTasks(registry, args) {
  requireKeys(args, ["status", "min_priority", "sort", "top"]);
  const status = args.status;
  if (status !== undefined && !STATUSES.includes(status)) {
    throw new Error("ARG");
  }
  const minimum = decodeInt(args.min_priority === undefined ? "0" : args.min_priority);
  const mode = args.sort === undefined ? "score" : args.sort;
  const top = decodeInt(args.top === undefined ? "5" : args.top);
  if (minimum < 0 || minimum > 9 || !SORTS.includes(mode) || top < 1 || top > 1000) {
    throw new Error("ARG");
  }
  const matches = registry.byStatus(status)
    .filter((task) => task.priority >= minimum)
    .sort((left, right) => compareTasks(left, right, mode));
  const shown = matches.slice(0, top);
  const lines = [`OK FILTER count=${matches.length} shown=${shown.length}`];
  shown.forEach((task) => {
    lines.push(`TASK id=${task.tid} name=${task.name} status=${taskStatus(task)} ` +
      `priority=${task.priority} duration=${task.duration} ` +
      `progress=${task.progress} deadline=${task.deadline} score=${taskScore(task)}`);
  });
  return lines;
}

module.exports = { filterTasks };
