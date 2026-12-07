"use strict";

const store = require("./store");

function score(task) {
  let base = task.prio * 1000;
  if (task.status === store.STATUS_DONE) {
    base -= 500;
  }
  let slack = 500 - Math.floor(task.deadline / 2);
  if (slack < 0) {
    slack = 0;
  }
  const bonus = 200 - Math.floor(task.dur / 50);
  return base + slack + bonus;
}

function compareRanked(left, right) {
  const leftScore = score(left);
  const rightScore = score(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.prio !== right.prio) {
    return right.prio - left.prio;
  }
  if (left.deadline !== right.deadline) {
    return left.deadline - right.deadline;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function ranked(state, limit) {
  const tasks = store.snapshot(state);
  tasks.sort(compareRanked);
  let size = tasks.length;
  if (limit < size) {
    size = limit;
  }
  const rows = [];
  for (let i = 0; i < size; i += 1) {
    rows.push(String(i + 1) + " " + tasks[i].id + " " + String(score(tasks[i])));
  }
  return rows;
}

function topK(state, limit) {
  const rows = ranked(state, limit);
  const lines = ["RANK " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i]);
  }
  return lines;
}

function bestId(state) {
  const tasks = store.snapshot(state);
  if (tasks.length === 0) {
    return "-";
  }
  tasks.sort(compareRanked);
  return tasks[0].id;
}

module.exports = {
  score,
  compareRanked,
  ranked,
  topK,
  bestId,
};
