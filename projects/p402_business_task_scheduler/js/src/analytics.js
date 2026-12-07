"use strict";

const ranking = require("./ranking");
const store = require("./store");
const parser = require("./parser");

function stats(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const [now, nowError] = parser.parseDomain(tokens[1], 0, 1000000);
  if (nowError !== null) {
    return [nowError];
  }
  let total = 0;
  let openCount = 0;
  let activeCount = 0;
  let doneCount = 0;
  let overdue = 0;
  let progressSum = 0;
  const deadlines = [];
  for (let index = 0; index < state.tasks.length; index += 1) {
    const task = state.tasks[index];
    total += 1;
    progressSum += task.progress;
    deadlines.push(task.deadline);
    const status = store.statusOf(task);
    if (status === store.STATUS_OPEN) {
      openCount += 1;
    } else if (status === store.STATUS_ACTIVE) {
      activeCount += 1;
    } else {
      doneCount += 1;
    }
    if (status !== store.STATUS_DONE && task.deadline < now) {
      overdue += 1;
    }
  }
  let average = 0;
  let median = 0;
  if (total > 0) {
    average = Math.floor(progressSum / total);
    deadlines.sort((left, right) => left - right);
    median = deadlines[Math.floor((total - 1) / 2)];
  }
  const report =
    "STATS tasks=" + total +
    " open=" + openCount +
    " active=" + activeCount +
    " done=" + doneCount +
    " overdue=" + overdue +
    " avg_progress=" + average +
    " median_deadline=" + median;
  return [report];
}

function sched(state, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (!parser.isWord(tokens[1])) {
    return ["ERR ARG"];
  }
  const [capacity, capacityError] = parser.parseDomain(tokens[2], 1, 100000);
  if (capacityError !== null) {
    return [capacityError];
  }
  const items = ranking.candidates(state, tokens[1]);
  items.sort(ranking.compareTasks);
  let used = 0;
  const picked = [];
  const skipped = [];
  for (let index = 0; index < items.length; index += 1) {
    const task = items[index];
    if (used + task.effort <= capacity) {
      used += task.effort;
      picked.push(task);
    } else {
      skipped.push(task);
    }
  }
  const lines = ["SCHED " + tokens[1] + " " + used + " " + skipped.length];
  for (let index = 0; index < picked.length; index += 1) {
    lines.push("S " + picked[index].id + " " + picked[index].effort);
  }
  for (let index = 0; index < skipped.length; index += 1) {
    lines.push("X " + skipped[index].id);
  }
  return lines;
}

module.exports = { stats, sched };
