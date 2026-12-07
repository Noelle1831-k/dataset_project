// Score ranking and greedy capacity planning.
"use strict";

const parser = require("./parser");
const store = require("./store");

function score_of(task) {
  return task.priority * 10000 - task.deadline;
}

function ranked_tasks(db, limit) {
  const tasks = store.ordered_tasks(db);
  tasks.sort((a, b) => {
    const delta = score_of(b) - score_of(a);
    if (delta !== 0) {
      return delta;
    }
    return a.id - b.id;
  });
  if (limit < tasks.length) {
    return tasks.slice(0, limit);
  }
  return tasks;
}

function candidate_tasks(db) {
  const candidates = [];
  for (const task of store.ordered_tasks(db)) {
    if (task.status === "TODO") {
      candidates.push(task);
    }
  }
  candidates.sort((a, b) => {
    if (a.priority !== b.priority) {
      return b.priority - a.priority;
    }
    if (a.deadline !== b.deadline) {
      return a.deadline - b.deadline;
    }
    return a.id - b.id;
  });
  return candidates;
}

function handle_rank(db, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parser.parse_int(args[0]);
  if (!parser.in_range(limit, 1, 1000000)) {
    return ["ERR ARG"];
  }
  const tasks = ranked_tasks(db, limit);
  const lines = ["RANK " + String(tasks.length)];
  let rank = 0;
  for (const task of tasks) {
    rank += 1;
    const row = ["ITEM", String(rank), String(task.id)];
    row.push(String(task.priority));
    row.push(String(task.duration));
    row.push(String(task.deadline));
    row.push(String(score_of(task)));
    row.push(task.title);
    lines.push(row.join(" "));
  }
  return lines;
}

function handle_plan(db, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const capacity = parser.parse_int(args[0]);
  if (!parser.in_range(capacity, 0, 100000)) {
    return ["ERR ARG"];
  }
  const scheduled = [];
  let used = 0;
  let skipped = 0;
  for (const task of candidate_tasks(db)) {
    if (used + task.duration <= capacity) {
      used += task.duration;
      scheduled.push(task);
    } else {
      skipped += 1;
    }
  }
  const lines = ["PLAN " + String(scheduled.length) + " " + String(used) + " " + String(skipped)];
  for (const task of scheduled) {
    const row = ["ITEM", String(task.id), String(task.priority)];
    row.push(String(task.duration));
    row.push(String(task.deadline));
    row.push(task.title);
    lines.push(row.join(" "));
  }
  return lines;
}

module.exports = {
  score_of: score_of,
  ranked_tasks: ranked_tasks,
  candidate_tasks: candidate_tasks,
  handle_rank: handle_rank,
  handle_plan: handle_plan,
};
