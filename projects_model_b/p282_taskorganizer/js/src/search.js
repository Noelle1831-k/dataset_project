"use strict";
// Predicate filtering, stable comparators and ranked selection.
const { DomainError, score } = require("./domain");
const { LexError, asInt, ensureKeys } = require("./lexer");
const { taskLine } = require("./metrics");
const SORTS = ["score", "start", "pri", "id"];

function numberField(fields, key, lo, hi, fallback) {
  return key in fields ? asInt(fields[key], lo, hi) : fallback;
}

function chooseComparator(order) {
  const byId = (a, b) => a.taskId < b.taskId ? -1 : a.taskId > b.taskId ? 1 : 0;
  if (order === "start") return (a, b) => a.start - b.start || byId(a, b);
  if (order === "pri") return (a, b) => a.pri - b.pri || a.start - b.start || byId(a, b);
  if (order === "id") return byId;
  return (a, b) => score(b) - score(a) || a.start - b.start || byId(a, b);
}

function filterTasks(registry, args) {
  const fields = ensureKeys(args, ["status", "pri_min", "pri_max", "start_from", "start_to", "sort", "limit"]);
  const priMin = numberField(fields, "pri_min", 1, 5, 1);
  const priMax = numberField(fields, "pri_max", 1, 5, 5);
  const startFrom = numberField(fields, "start_from", 0, 1000, 0);
  const startTo = numberField(fields, "start_to", 0, 1000, 1000);
  const limit = numberField(fields, "limit", 1, 20, 10);
  const order = fields.sort || "score";
  if (!SORTS.includes(order)) throw new LexError("SYNTAX");
  if ("status" in fields && fields.status !== "pending" && fields.status !== "done") throw new LexError("SYNTAX");
  if (priMin > priMax || startFrom > startTo) throw new DomainError("RANGE");
  const picked = Object.values(registry.tasks).filter((task) => {
    if (task.pri < priMin || task.pri > priMax) return false;
    if (task.start < startFrom || task.start > startTo) return false;
    if (fields.status === "pending" && task.done) return false;
    if (fields.status === "done" && !task.done) return false;
    return true;
  });
  picked.sort(chooseComparator(order));
  const selected = picked.slice(0, limit);
  const lines = [`RESULT count=${selected.length}`];
  for (const task of selected) lines.push(taskLine(task));
  return lines;
}

function leaderboard(registry, args) {
  const fields = ensureKeys(args, ["limit"]);
  const limit = numberField(fields, "limit", 1, 20, 10);
  const picked = Object.values(registry.tasks).filter((task) => !task.done);
  picked.sort(chooseComparator("score"));
  const selected = picked.slice(0, limit);
  const lines = [`LEADERBOARD count=${selected.length}`];
  selected.forEach((task, index) => lines.push(`RANK n=${index + 1} id=${task.taskId} score=${score(task)}`));
  return lines;
}

module.exports = { filterTasks, leaderboard };
