"use strict";

const { PENDING, STATUSES, taskLine } = require("./domain");
const { LexError, cleanWord, parseUint, requireKeys } = require("./lexer");

function filterTasks(repo, args) {
  requireKeys(args, ["status", "pri", "tag", "min_dur", "max_dur"]);
  const status = args.status === undefined ? "" : args.status.toLowerCase();
  if (status !== "" && !STATUSES.includes(status)) throw new LexError("ARG");
  const pri = args.pri === undefined ? undefined : parseUint(args.pri, 1, 5);
  const tag = args.tag === undefined ? undefined : cleanWord(args.tag, 16);
  const low = args.min_dur === undefined ? 1 : parseUint(args.min_dur, 1, 1440);
  const high = args.max_dur === undefined ? 1440 : parseUint(args.max_dur, 1, 1440);
  if (low > high) throw new LexError("ARG");
  const selected = [];
  for (const task of repo.tasks.values()) {
    if (status !== "" && task.status !== status) continue;
    if (pri !== undefined && task.pri !== pri) continue;
    if (tag !== undefined && task.tag !== tag) continue;
    if (task.duration < low || task.duration > high) continue;
    selected.push(task);
  }
  selected.sort((a, b) => (b.pri - a.pri) || (a.slot - b.slot) || (a.taskId - b.taskId));
  const total = selected.reduce((sum, task) => sum + task.duration, 0);
  const lines = [`FILTER count=${selected.length} total=${total}`];
  for (const task of selected) lines.push(taskLine(task));
  return lines.join("\n");
}

function earliestFit(occupied, duration) {
  let cursor = 0;
  for (const [start, end] of occupied) {
    if (start - cursor >= duration) return cursor;
    if (end > cursor) cursor = end;
  }
  return 1440 - cursor >= duration ? cursor : undefined;
}

function schedule(repo, args) {
  requireKeys(args, []);
  const pending = [];
  for (const task of repo.tasks.values()) {
    if (task.status === PENDING) pending.push(task);
  }
  pending.sort((a, b) =>
    (b.pri - a.pri) || (a.duration - b.duration) ||
    (a.slot - b.slot) || (a.taskId - b.taskId));
  const occupied = [];
  const plan = [];
  let unplaced = 0;
  for (const task of pending) {
    const start = earliestFit(occupied, task.duration);
    if (start === undefined) {
      unplaced += 1;
      continue;
    }
    const end = start + task.duration;
    occupied.push([start, end]);
    occupied.sort((a, b) => a[0] - b[0]);
    plan.push({ start, end, task });
  }
  plan.sort((a, b) => (a.start - b.start) || (a.task.taskId - b.task.taskId));
  const makespan = plan.length === 0 ? 0 : Math.max(...plan.map((row) => row.end));
  const lines = [`PLAN placed=${plan.length} unplaced=${unplaced} makespan=${makespan}`];
  for (const row of plan) {
    lines.push(`SLOT start=${row.start} end=${row.end} id=${row.task.taskId} pri=${row.task.pri}`);
  }
  return lines.join("\n");
}

module.exports = { filterTasks, schedule };
